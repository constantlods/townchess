#include "TCGame.h"

#include "Camera/CameraActor.h"
#include "CineCameraActor.h"
#include "CineCameraComponent.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/FontFace.h"
#include "Engine/Texture2D.h"
#include "Animation/SkeletalMeshActor.h"
#include "Components/SkeletalMeshComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "AudioDevice.h"
#include "Engine/GameViewportClient.h"
#include "UnrealClient.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Engine/TextureRenderTarget2D.h"
#include "DynamicRHI.h"
#include "RHIGlobals.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Misc/Parse.h"
#include "TCBoard.h"
#include "TCClipboard.h"
#include "TCCoreClient.h"
#include "TCLocalCore.h"
#include "TCLog.h"

namespace
{
	FString ClockText(double Ms)
	{
		const int32 Total = FMath::Max(0, FMath::CeilToInt32(Ms / 1000.0));
		return FString::Printf(TEXT("%02d:%02d"), Total / 60, Total % 60);
	}

	FString ResultText(const FTCGameState& S, const FString& Me)
	{
		static const TMap<FString, FString> Why = {
			{TEXT("checkmate"), TEXT("CHECKMATE")}, {TEXT("stalemate"), TEXT("STALEMATE")}, {TEXT("insufficient_material"), TEXT("DRAW - NO MATING MATERIAL")},
			{TEXT("threefold_repetition"), TEXT("DRAW - REPETITION")}, {TEXT("fivefold_repetition"), TEXT("DRAW - FIVEFOLD REPETITION")},
			{TEXT("fifty_move"), TEXT("DRAW - FIFTY MOVES")}, {TEXT("seventy_five_move"), TEXT("DRAW - SEVENTY-FIVE MOVES")},
			{TEXT("agreement"), TEXT("DRAW AGREED")}, {TEXT("resignation"), TEXT("RESIGNATION")}, {TEXT("timeout"), TEXT("TIME")},
			{TEXT("timeout_vs_insufficient"), TEXT("TIME - DRAW, NO MATING MATERIAL")}, {TEXT("abandoned"), TEXT("ABANDONED")},
			{TEXT("abandoned_vs_insufficient"), TEXT("ABANDONED - DRAW")}, {TEXT("aborted"), TEXT("ABORTED")}};
		const FString Head = Why.Contains(S.Termination) ? Why[S.Termination] : S.Status.ToUpper();
		const FString Tail = S.Winner.IsEmpty() ? TEXT("") : (S.Winner == Me ? TEXT("  -  YOU WIN") : TEXT("  -  YOU LOSE"));
		return Head + Tail;
	}
}

// ─────────────────────────────── game mode ───────────────────────────────

ATCGameMode::ATCGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	PlayerControllerClass = ATCPlayerController::StaticClass();
	HUDClass = ATCHUD::StaticClass();
	DefaultPawnClass = nullptr;
}

FString ATCGameMode::GetServerLabel() const
{
	return IsOnline() ? ServerUrl : TEXT("local core");
}

/** The character group an actor belongs to: TC_Opponent_<id> (roster) or TC_PlayerBody (first-person arms). */
/** Quality on start: hardware-ray-traced Lumen and RT shadows plus Epic scalability on GPUs that support ray tracing
 *  (the owner's RTX); software Lumen at High elsewhere (the RX 6650 XT target). -tcquality=low|medium|high|epic|cinematic
 *  overrides; DLSS is switched on when its plugin is present (its cvars are simply ignored otherwise). */
void ATCGameMode::SetQuality(const FString& Choice)
{
	Quality = Choice.IsEmpty() ? TEXT("auto") : Choice.ToLower();
	GConfig->SetString(TEXT("TownChess"), TEXT("Quality"), *Quality, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
	GConfig->GetString(TEXT("TownChess"), TEXT("Quality"), Quality, GGameUserSettingsIni);
	ApplyQualityPreset();
	GConfig->GetFloat(TEXT("TownChess"), TEXT("Volume"), Volume, GGameUserSettingsIni);
	SetVolume(Volume);
	// ward ambience (ue5/tools/audio/ambience.py), looping for the whole session; the sting plays at the end of a game
	if (USoundBase* Amb = LoadObject<USoundBase>(nullptr, TEXT("/Game/TownChess/Audio/S_TC_Ambience.S_TC_Ambience")))
	{
		Ambience = UGameplayStatics::SpawnSound2D(this, Amb, 0.55f, 1.f, 0.f, nullptr, true, false);
	}
	Sting = LoadObject<USoundBase>(nullptr, TEXT("/Game/TownChess/Audio/S_TC_Sting.S_TC_Sting"));
}

void ATCGameMode::SetVolume(float V)
{
	Volume = FMath::Clamp(V, 0.f, 1.f);
	GConfig->SetFloat(TEXT("TownChess"), TEXT("Volume"), Volume, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
	if (FAudioDeviceHandle Dev = GEngine ? GEngine->GetMainAudioDevice() : FAudioDeviceHandle(); Dev.IsValid()) Dev->SetTransientPrimaryVolume(Volume);
}

void ATCGameMode::ApplyQualityPreset()
{
	FString Q = Quality;
	const bool bRT = GRHISupportsRayTracing && GRHISupportsRayTracingShaders;
	FParse::Value(FCommandLine::Get(), TEXT("-tcquality="), Q);
	if (Q.IsEmpty() || Q == TEXT("auto")) Q = bRT ? TEXT("epic") : TEXT("high");
	const int32 Level = Q == TEXT("low") ? 0 : Q == TEXT("medium") ? 1 : Q == TEXT("high") ? 2 : Q == TEXT("cinematic") ? 4 : 3;
	auto Exec = [this](const FString& C) { GEngine->Exec(GetWorld(), *C); };
	for (const TCHAR* G : { TEXT("ViewDistanceQuality"), TEXT("AntiAliasingQuality"), TEXT("ShadowQuality"), TEXT("GlobalIlluminationQuality"),
		TEXT("ReflectionQuality"), TEXT("PostProcessQuality"), TEXT("TextureQuality"), TEXT("EffectsQuality"), TEXT("ShadingQuality") })
	{
		Exec(FString::Printf(TEXT("sg.%s %d"), G, Level));
	}
	const bool bHW = bRT && Level >= 3;
	Exec(FString::Printf(TEXT("r.Lumen.HardwareRayTracing %d"), bHW ? 1 : 0));
	Exec(FString::Printf(TEXT("r.Lumen.Reflections.HardwareRayTracing %d"), bHW ? 1 : 0));
	Exec(FString::Printf(TEXT("r.RayTracing.Shadows %d"), bHW ? 1 : 0));
	Exec(TEXT("r.NGX.DLSS.Enable 1"));
	// C19/C20 (judge runs 10-17 V5: speckled, then stair-stepped shadow edges under the lamp): VSM local-light texel dither
	// 0.3 and pages 1.5 LOD finer, Epic and up only (finer pages cost page-pool memory and time on smaller GPUs); the
	// lower tiers get the engine defaults back when the preset changes
	Exec(FString::Printf(TEXT("r.Shadow.Virtual.SMRT.TexelDitherScaleLocal %s"), Level >= 3 ? TEXT("0.3") : TEXT("1.0")));
	Exec(FString::Printf(TEXT("r.Shadow.Virtual.ResolutionLodBiasLocal %s"), Level >= 3 ? TEXT("-1.5") : TEXT("0.0")));
	// Explicit render resolution per tier (renderer audit D1): the engine default left the 1440p player on a 60.6% TSR
	// frame. With shadows on the three lamp lights only (lighting C2.3) the GPU cost at 1440p is ~3.3 ms fixed + ~14 ms
	// per full-resolution frame (editor CSV: 8.42 ms at 60.6%, 11.14 ms at 75%, 17.32 ms at 100%), so Epic renders at
	// 83% (~13 ms, the rendering architect's recommendation). C13 (judge run 10 fix 2: the TSR frame loses 15-25 % of
	// the local edge energy, the largest single V2 cost): 90% (~14.6 ms by the same fit; the 83% gate measured 82.8 fps
	// average / 74.5 1% low at 1440p, so ~75 / 67 expected, inside S3's 60 / 45).
	// -tcscreenpct= overrides it for benchmarks.
	int32 Pct = Level >= 4 ? 100 : Level == 3 ? 90 : Level == 2 ? 67 : Level == 1 ? 58 : 50;
	FParse::Value(FCommandLine::Get(), TEXT("-tcscreenpct="), Pct);
	Pct = FMath::Clamp(Pct, 25, 200);
	Exec(TEXT("r.ScreenPercentage.Default.Desktop.Mode 0"));
	Exec(FString::Printf(TEXT("r.ScreenPercentage %d"), Pct));
	UE_LOG(LogTownChess, Log, TEXT("quality: %s (level %d), hardware ray tracing %s, screen percentage %d"), *Q, Level, bHW ? TEXT("on") : TEXT("off"), Pct);
}

static FName OpponentTagOf(const AActor* A)
{
	for (const FName& T : A->Tags)
	{
		if (T.ToString().StartsWith(TEXT("TC_Opponent_")) || T == TEXT("TC_PlayerBody")) return T;
	}
	return NAME_None;
}

void ATCGameMode::ApplyPlayerLook(const FString& Look)
{
	PlayerLook = Look.IsEmpty() ? TEXT("bare") : Look.ToLower();
	TArray<FString> Want;
	PlayerLook.ParseIntoArray(Want, TEXT("+"));
	int32 Shown = 0;
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		for (const FName& T : It->Tags)
		{
			const FString S = T.ToString();
			if (!S.StartsWith(TEXT("TC_PlayerOpt_"))) continue;
			const bool bOn = Want.Contains(S.RightChop(13));
			It->SetActorHiddenInGame(!bOn);
			Shown += bOn ? 1 : 0;
		}
	}
	// skin variants are material swaps on the player's body (MI_PlayerSkin_<bare|dirty|scarred>, render artist pass 53;
	// /Game/TownChess/Characters/PlayerSkin is always cooked); the look names at most one of them, bare otherwise
	FString Skin = TEXT("bare");
	for (const FString& W : Want) if (W == TEXT("dirty") || W == TEXT("scarred") || W == TEXT("gloves") || W == TEXT("tattooed")) Skin = W;
	UMaterialInterface* SkinMat = LoadObject<UMaterialInterface>(nullptr, *FString::Printf(TEXT("/Game/TownChess/Characters/PlayerSkin/MI_PlayerSkin_%s.MI_PlayerSkin_%s"), *Skin, *Skin));
	if (SkinMat)
	{
		for (TActorIterator<ASkeletalMeshActor> It(GetWorld()); It; ++It)
		{
			if (It->ActorHasTag(TEXT("TC_PlayerBody")) && It->ActorHasTag(TEXT("TC_Body"))) It->GetSkeletalMeshComponent()->SetMaterial(0, SkinMat);
		}
	}
	GConfig->SetString(TEXT("TownChess"), TEXT("PlayerLook"), *PlayerLook, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
	UE_LOG(LogTownChess, Log, TEXT("player look: %s (%d parts shown, skin %s%s)"), *PlayerLook, Shown, *Skin, SkinMat ? TEXT("") : TEXT(" not found"));
}

void ATCGameMode::ApplyOpponent(const FString& Id)
{
	const FName Want(*(TEXT("TC_Opponent_") + Id));
	bool bFound = false;
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		const FName T = OpponentTagOf(*It);
		if (T != NAME_None && T == Want) bFound = true;
	}
	const FName Show = bFound ? Want : FName(TEXT("TC_Opponent_caged"));
	TMap<FName, USkeletalMeshComponent*> Bodies;
	for (TActorIterator<ASkeletalMeshActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("TC_Body"))) Bodies.Add(OpponentTagOf(*It), It->GetSkeletalMeshComponent());
	}
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		const FName T = OpponentTagOf(*It);
		if (T == NAME_None) continue;
		if (T != TEXT("TC_PlayerBody"))
		{
			It->SetActorHiddenInGame(T != Show);
			It->SetActorEnableCollision(T == Show);
		}
		if (It->ActorHasTag(TEXT("TC_FollowBody")))
		{
			if (USkeletalMeshComponent* const* B = Bodies.Find(T))
			{
				Cast<ASkeletalMeshActor>(*It)->GetSkeletalMeshComponent()->SetLeaderPoseComponent(*B);
			}
		}
	}
	OpponentShown = Show.ToString().RightChop(12);
	UE_LOG(LogTownChess, Log, TEXT("opponent: %s%s"), *OpponentShown, bFound ? TEXT("") : TEXT(" (requested one not in the level)"));
}

void ATCGameMode::BeginPlay()
{
	Super::BeginPlay();
	// Opponent roster: every character is built into the level, tagged TC_Opponent_<id>. Show the selected one
	// (-tcopponent=<id>, default "caged") and hide the rest. MetaHuman faces/outfits are separate skeletal mesh actors
	// that follow their own body's skeleton (leader pose), which is runtime state and so is linked here.
	ApplyQualityPreset();
	// First-person arms: the player's own MetaHuman body sits at the camera; its head (and neck) must not be drawn.
	for (TActorIterator<ASkeletalMeshActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(TEXT("TC_PlayerBody")) && It->ActorHasTag(TEXT("TC_Body")))
		{
			It->GetSkeletalMeshComponent()->HideBoneByName(TEXT("neck_01"), EPhysBodyOp::PBO_None);
			It->GetSkeletalMeshComponent()->SetCastShadow(true);
		}
	}
	FString OpponentId = TEXT("caged");
	FParse::Value(FCommandLine::Get(), TEXT("-tcopponent="), OpponentId);
	ApplyOpponent(OpponentId);
	// default: the reference panel's hands (grimy, institutional sleeve, a watch on the left wrist; render artist pass 64)
	FString Look = TEXT("dirty+sleeves+watch");
	GConfig->GetString(TEXT("TownChess"), TEXT("PlayerLook"), Look, GGameUserSettingsIni);
	FParse::Value(FCommandLine::Get(), TEXT("-tclook="), Look);
	ApplyPlayerLook(Look);
	FParse::Value(FCommandLine::Get(), TEXT("-tcserver="), ServerUrl);
	FParse::Value(FCommandLine::Get(), TEXT("-tcauto="), Auto);
	FParse::Value(FCommandLine::Get(), TEXT("-tcname="), Username);
	FParse::Value(FCommandLine::Get(), TEXT("-tcsmoke="), SmokePlies);
	bSmokeReview = FParse::Param(FCommandLine::Get(), TEXT("tcsmokereview"));  // then resign, review, step every ply
	if (SmokePlies > 0)
	{
		if (Auto.IsEmpty()) Auto = TEXT("cpu:novice:w:untimed");
		SmokeDeadline = FPlatformTime::Seconds() + 600.0;
		UE_LOG(LogTownChess, Log, TEXT("smoke test: %d plies"), SmokePlies);
	}
	UGameInstance* GI = GetGameInstance();
	UTCCoreClient* Core = GI->GetSubsystem<UTCCoreClient>();
	Core->OnConnectionChanged.AddDynamic(this, &ATCGameMode::OnConnection);
	Core->OnState.AddDynamic(this, &ATCGameMode::OnState);
	for (TActorIterator<AActor> It(GetWorld()); It; ++It)
	{
		if (It->Tags.Contains(TEXT("TC_SeatMirror"))) SeatOriginals.Add(*It, It->GetActorTransform());
	}
	if (IsOnline())
	{
		Core->Connect(ServerUrl, TEXT(""), Username);
	}
	else
	{
		UTCLocalCore* Local = GI->GetSubsystem<UTCLocalCore>();
		Local->OnReady.AddDynamic(this, &ATCGameMode::OnCoreReady);
		if (Local->IsReady()) OnCoreReady(Local->GetUrl()); else Local->Start();
	}
}

void ATCGameMode::Tick(float Dt)
{
	Super::Tick(Dt);
	if (SmokePlies > 0)
	{
		// frame times for the beta performance check (BETA S3): skip the first 10 s (shader warm-up, streaming)
		if (FPlatformTime::Seconds() > SmokeDeadline - 600.0 + 10.0) FrameTimes.Add(FApp::GetDeltaTime());
		SmokeTick();
	}
}

void ATCGameMode::SmokeTick()
{
	UTCCoreClient* C = GetGameInstance()->GetSubsystem<UTCCoreClient>();
	ATCBoard* B = Cast<ATCBoard>(UGameplayStatics::GetActorOfClass(GetWorld(), ATCBoard::StaticClass()));
	if (!C || !B) return;
	if (FPlatformTime::Seconds() > SmokeDeadline) { SmokeFinish(TEXT("timeout")); return; }
	const FTCGameState& S = C->GetState();
	if (!C->HasGame() || B->IsAnimating() || B->IsAwaitingCore()) return;
	// Only a game this run started counts: the local core may restore an unfinished game from its journal (an earlier
	// run), which would otherwise "pass" with its old plies. Resign and leave it, then play our own.
	if (SmokeGameId.IsEmpty())
	{
		if (bAutoDone && S.IsActive() && S.History.Num() == 0) { SmokeGameId = S.Id; SmokeLog.Add(FString::Printf(TEXT("own game %s vs %s"), *S.Id, *(S.White.AiLevel + S.Black.AiLevel))); }
		else if (S.IsActive()) { if (!bSmokeResigned) { SmokeLog.Add(TEXT("resigning a restored game ") + S.Id); C->Resign(); bSmokeResigned = true; } return; }
		else { C->LeaveGame(); bAutoDone = false; TryAutoStart(); return; }  // the auto-start was refused ("busy") by the restored game: start ours now (no new connection event would)
	}
	if (S.Id != SmokeGameId) return;
	const int32 Ply = S.History.Num();
	if (Ply != SmokeChecked)
	{
		// every authoritative position must be shown exactly, without a silent repair
		const bool bOk = B->IsInSync() && B->GetResyncs() == 0 && B->GetPhysicalMismatches() == 0;
		if (!bOk) ++SmokeFailures;
		SmokeLog.Add(FString::Printf(TEXT("ply %d %s %s"), Ply, Ply > 0 ? *S.History.Last().San : TEXT("start"), bOk ? TEXT("ok") : TEXT("MISMATCH")));
		SmokeChecked = Ply;
	}
	if (S.IsFinished() || Ply >= SmokePlies)
	{
		if (bSmokeReview) SmokeReviewTick(C, B);
		else SmokeFinish(S.IsFinished() ? S.Status : TEXT("plies reached"));
		return;
	}
	if (!C->IsMyTurn() || S.LegalMoves.Num() == 0) return;
	const FString Mv = S.LegalMoves[0];
	B->ClickSquare(Mv.Left(2));
	if (B->ClickSquare(Mv.Mid(2, 2)) == ETCClickResult::NeedsPromotion) B->ChoosePromotion(Mv.Len() == 5 ? Mv.Mid(4, 1) : TEXT("q"));
}

void ATCGameMode::SmokeReviewTick(UTCCoreClient* C, ATCBoard* B)
{
	// packaged-build proof of the post-game review: the bundled core must find its bundled engine
	const FTCGameState& S = C->GetState();
	if (S.IsActive()) { if (!bSmokeReviewResigned) { C->Resign(); bSmokeReviewResigned = true; } return; }
	const FString Status = C->GetReviewStatus();
	if (Status.IsEmpty()) { C->RequestReview(); SmokeLog.Add(FString::Printf(TEXT("review requested for %d plies"), S.History.Num())); return; }
	if (Status == TEXT("analysing")) return;  // SmokeDeadline bounds the wait
	if (Status == TEXT("failed"))
	{
		++SmokeFailures;
		SmokeLog.Add(TEXT("REVIEW FAILED: ") + C->GetReviewError().Replace(TEXT("\""), TEXT("'")));
		SmokeFinish(TEXT("review failed"));
		return;
	}
	const FTCReview& R = C->GetReview();
	int32 Bad = R.Plies.Num() == S.History.Num() ? 0 : 1;
	FString Classes;
	for (int32 k = 0; k <= R.Plies.Num(); ++k)
	{
		B->ShowReviewPosition(R.FenAt(k), TEXT(""), TEXT(""), TEXT(""), TEXT(""));
		if (!B->IsReviewInSync() || B->GetPhysicalMismatches() != 0) ++Bad;
		if (k > 0) Classes += (k > 1 ? TEXT(" ") : TEXT("")) + R.Plies[k - 1].San + TEXT(":") + R.Plies[k - 1].Classification;
	}
	B->EndReview();
	if (!B->IsInSync()) ++Bad;
	SmokeFailures += Bad;
	SmokeLog.Add(FString::Printf(TEXT("review %s: engine %s depth %d, %d plies, accuracy w %.1f b %.1f, %d display failures"),
		Bad ? TEXT("MISMATCH") : TEXT("ok"), *R.Engine, R.Depth, R.Plies.Num(), R.AccuracyW, R.AccuracyB, Bad));
	SmokeLog.Add(Classes);
	SmokeFinish(Bad ? TEXT("review mismatch") : TEXT("review ok"));
}

void ATCGameMode::SmokeFinish(const FString& Why)
{
	UTCCoreClient* C = GetGameInstance()->GetSubsystem<UTCCoreClient>();
	UTCLocalCore* L = GetGameInstance()->GetSubsystem<UTCLocalCore>();
	const bool bPass = SmokeFailures == 0 && !SmokeGameId.IsEmpty() && SmokeChecked >= FMath::Min(SmokePlies, 2) && Why != TEXT("timeout");
	FString Json = FString::Printf(TEXT("{\n  \"pass\": %s,\n  \"reason\": \"%s\",\n  \"plies\": %d,\n  \"failures\": %d,\n  \"rhi\": \"%s\",\n  \"corePid\": %d,\n  \"coreUrl\": \"%s\",\n  \"log\": [\n"),
		bPass ? TEXT("true") : TEXT("false"), *Why, SmokeChecked, SmokeFailures, GDynamicRHI ? GDynamicRHI->GetName() : TEXT("?"), L ? L->GetCorePid() : 0, L ? *L->GetUrl() : TEXT(""));
	for (int32 i = 0; i < SmokeLog.Num(); ++i) Json += FString::Printf(TEXT("    \"%s\"%s\n"), *SmokeLog[i], i + 1 < SmokeLog.Num() ? TEXT(",") : TEXT(""));
	// performance (BETA S3): average fps and the 1% low over the measured frames, and the resolution rendered
	double Sum = 0;
	for (const double F : FrameTimes) Sum += F;
	TArray<double> Sorted = FrameTimes;
	Sorted.Sort();
	const double Avg = FrameTimes.Num() ? FrameTimes.Num() / FMath::Max(Sum, 1e-6) : 0.0;
	const double P99 = Sorted.Num() ? Sorted[FMath::Clamp(int32(Sorted.Num() * 0.99), 0, Sorted.Num() - 1)] : 0.0;
	const FIntPoint Res = GEngine && GEngine->GameViewport && GEngine->GameViewport->Viewport ? GEngine->GameViewport->Viewport->GetSizeXY() : FIntPoint::ZeroValue;
	Json += FString::Printf(TEXT("  ],\n  \"frames\": %d,\n  \"avgFps\": %.1f,\n  \"low1Fps\": %.1f,\n  \"resolution\": \"%dx%d\",\n  \"quality\": \"%s\"\n}\n"),
		FrameTimes.Num(), Avg, P99 > 0 ? 1.0 / P99 : 0.0, Res.X, Res.Y, *Quality);
	FFileHelper::SaveStringToFile(Json, *(FPaths::ProjectSavedDir() / TEXT("TownChess") / TEXT("smoke.json")));
	UE_LOG(LogTownChess, Log, TEXT("smoke test %s (%s, %d plies, %d failures)"), bPass ? TEXT("PASS") : TEXT("FAIL"), *Why, SmokeChecked, SmokeFailures);
	SmokePlies = 0;
	FGenericPlatformMisc::RequestExit(false);
}

void ATCGameMode::EndPlay(const EEndPlayReason::Type Reason)
{
	// subsystems outlive the level: never leave delegates pointing at a dead game mode
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UTCCoreClient* C = GI->GetSubsystem<UTCCoreClient>()) { C->OnConnectionChanged.RemoveAll(this); C->OnState.RemoveAll(this); }
		if (UTCLocalCore* L = GI->GetSubsystem<UTCLocalCore>()) L->OnReady.RemoveAll(this);
	}
	Super::EndPlay(Reason);
}

void ATCGameMode::OnCoreReady(const FString& Url)
{
	UGameInstance* GI = GetGameInstance();
	UTCCoreClient* Core = GI->GetSubsystem<UTCCoreClient>();
	// after a core restart the client is already reconnecting to the same URL? the port changes, so reconnect
	Core->Connect(Url, GI->GetSubsystem<UTCLocalCore>()->GetSecret(), Username);
}

void ATCGameMode::OnConnection(const FString& State) { TryAutoStart(); }

void ATCGameMode::TryAutoStart()
{
	UTCCoreClient* Core = GetGameInstance()->GetSubsystem<UTCCoreClient>();
	if (Core->GetConnection() != ETCConnection::Welcomed || bAutoDone || Auto.IsEmpty() || (Core->HasGame() && !Core->GetState().IsFinished())) return;
	TArray<FString> Parts;
	Auto.ParseIntoArray(Parts, TEXT(":"));
	if (Parts.Num() >= 1 && Parts[0] == TEXT("cpu"))
	{
		bAutoDone = true;
		FString StartFen;  // -tcstartfen=<FEN with _ for spaces> (autotests; needs -tcallowstartfen for the local core)
#if !UE_BUILD_SHIPPING
		if (FParse::Value(FCommandLine::Get(), TEXT("-tcstartfen="), StartFen)) StartFen.ReplaceInline(TEXT("_"), TEXT(" "));
#endif
		Core->CreateAiGame(Parts.IsValidIndex(1) ? Parts[1] : TEXT("patient"), Parts.IsValidIndex(2) ? Parts[2] : TEXT("w"), Parts.IsValidIndex(3) ? Parts[3] : TEXT("5+0"), StartFen);
	}
	else if (Parts.Num() >= 1 && Parts[0] == TEXT("private"))
	{
		bAutoDone = true;
		Core->CreatePrivate(Parts.IsValidIndex(1) ? Parts[1] : TEXT("5+0"));
	}
	else if (Parts.Num() >= 2 && Parts[0] == TEXT("join"))
	{
		bAutoDone = true;
		Core->JoinGame(Parts[1]);
	}
}

void ATCGameMode::OnState(const FTCGameState& State, const FString& Reason)
{
	const FString Color = GetGameInstance()->GetSubsystem<UTCCoreClient>()->GetMyColor();
	if (!Color.IsEmpty() && Color != SeatApplied) ApplySeat(Color);
	// the end-of-game sting, once per game, only when it ends while we watch (not for a restored or joined finished game)
	const bool bFin = State.IsFinished();
	if (bFin && !bSawFinish && bSawActive && State.Id == ActiveId && Sting) UGameplayStatics::PlaySound2D(this, Sting, 0.9f);
	if (State.IsActive()) { bSawActive = true; ActiveId = State.Id; bSawFinish = false; }
	if (bFin) bSawFinish = true;
}

void ATCGameMode::ApplySeat(const FString& Color)
{
	SeatApplied = Color;
	ATCBoard* Board = Cast<ATCBoard>(UGameplayStatics::GetActorOfClass(GetWorld(), ATCBoard::StaticClass()));
	const float Cx = Board ? Board->GetActorLocation().X : 0.f;
	if (!FParse::Param(FCommandLine::Get(), TEXT("tcmirrorroom")))
	{
		// The player always sits in the dressed seat (lamp, cart, the room behind the opponent); as Black the board
		// turns round so Black's pieces are nearest. The board maps squares through its own transform (drawing, clicks).
		if (Board) Board->SetActorRotation(FRotator(0.f, Color == TEXT("b") ? 180.f : 0.f, 0.f));
		UE_LOG(LogTownChess, Log, TEXT("seat: %s (board turned %d)"), Color == TEXT("w") ? TEXT("White") : TEXT("Black"), Color == TEXT("b") ? 180 : 0);
		return;
	}
	for (const auto& KV : SeatOriginals)
	{
		if (!KV.Key.IsValid()) continue;
		FTransform T = KV.Value;
		if (Color == TEXT("b"))
		{
			// the table is symmetric across the board centre: put the opponent, hands, chair and lamp on the other side
			FVector L = T.GetLocation();
			L.X = 2.f * Cx - L.X;
			L.Y = -L.Y;
			T.SetLocation(L);
			T.SetRotation((FRotator(0, 180, 0).Quaternion() * T.GetRotation()));
		}
		KV.Key->SetActorTransform(T);
	}
	UE_LOG(LogTownChess, Log, TEXT("seat: %s"), Color == TEXT("w") ? TEXT("White") : TEXT("Black"));
}

// ─────────────────────────────── controller ───────────────────────────────

ATCPlayerController::ATCPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	DefaultMouseCursor = EMouseCursor::Default;
}

// top view framing: the board (55 cm square) fills the frame's height with a margin at the default 16:9 filmback;
// -tctopheight= / -tctopfocal= override for tuning
static float TopViewHeightCm = 78.f;  // tv2: at 100 cm the board filled a third of the frame
static float TopViewFocalMm = 18.f;
static float TopViewTiltDeg = 25.f;

void ATCPlayerController::BeginPlay()
{
	Super::BeginPlay();
	SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
	GConfig->GetFloat(TEXT("TownChess"), TEXT("ViewHeight"), ViewHeight, GGameUserSettingsIni);
	FParse::Value(FCommandLine::Get(), TEXT("-tcview="), ViewHeight);
	ViewHeight = FMath::Clamp(ViewHeight, 0.f, 1.f);
	bTopView = FParse::Param(FCommandLine::Get(), TEXT("tctopview"));
	FParse::Value(FCommandLine::Get(), TEXT("-tctopheight="), TopViewHeightCm);
	FParse::Value(FCommandLine::Get(), TEXT("-tctopfocal="), TopViewFocalMm);
	FParse::Value(FCommandLine::Get(), TEXT("-tctoptilt="), TopViewTiltDeg);
	if (UTCCoreClient* C = Core()) C->OnState.AddDynamic(this, &ATCPlayerController::OnState);
	OnState(FTCGameState(), TEXT("init"));
}

void ATCPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
	if (UTCCoreClient* C = Core()) C->OnState.RemoveAll(this);
	Super::EndPlay(Reason);
}

void ATCPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ATCPlayerController::OnClick);
	InputComponent->BindKey(EKeys::LeftMouseButton, IE_Released, this, &ATCPlayerController::OnRelease);
	InputComponent->BindKey(EKeys::AnyKey, IE_Pressed, this, &ATCPlayerController::OnKey);
	InputComponent->BindKey(EKeys::MouseScrollUp, IE_Pressed, this, &ATCPlayerController::ViewUp);
	InputComponent->BindKey(EKeys::MouseScrollDown, IE_Pressed, this, &ATCPlayerController::ViewDown);
}

void ATCPlayerController::SetViewHeight(float V)
{
	ViewHeight = FMath::Clamp(V, 0.f, 1.f);
	GConfig->SetFloat(TEXT("TownChess"), TEXT("ViewHeight"), ViewHeight, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

void ATCPlayerController::ApplyView(float Dt)
{
	// moves the seat camera the level placed (TC_Camera_White/Black): up and slightly forward, pitched further down
	AActor* T = GetViewTarget();
	if (!T || !(T->ActorHasTag(TEXT("TC_Camera_White")) || T->ActorHasTag(TEXT("TC_Camera_Black")))) return;
	ACineCameraActor* Cine = Cast<ACineCameraActor>(T);
	if (ViewCam.Get() != T)
	{
		ViewCam = T; ViewBaseLoc = T->GetActorLocation(); ViewBaseRot = T->GetActorRotation(); ViewShown = -1.f;
		ViewBaseFocal = Cine ? Cine->GetCineCameraComponent()->CurrentFocalLength : 0.f;
	}
	const float Was = ViewShown, TopWas = TopShown;
	ViewShown = ViewShown < 0.f ? ViewHeight : FMath::FInterpTo(ViewShown, ViewHeight, Dt, 8.f);
	TopShown = TopShown < 0.f ? (bTopView ? 1.f : 0.f) : FMath::FInterpConstantTo(TopShown, bTopView ? 1.f : 0.f, Dt, 1.6f);
	if (FMath::IsNearlyEqual(Was, ViewShown, 1e-4f) && FMath::IsNearlyEqual(TopWas, TopShown, 1e-4f)) return;
	const FVector Fwd = FVector(ViewBaseRot.Vector().X, ViewBaseRot.Vector().Y, 0.f).GetSafeNormal();
	// higher, a little steeper and a little wider: the board opens up (no piece hides another) while the opponent's
	// face stays at the top of the frame (pass 47: pitching 18 deg down from 24 cm higher cut his head off)
	FVector Loc = ViewBaseLoc + FVector(0, 0, 28.f * ViewShown) + Fwd * (5.f * ViewShown);
	FRotator Rot = ViewBaseRot;
	Rot.Pitch -= 10.f * ViewShown;
	float Focal = ViewBaseFocal * (1.f - 0.2f * ViewShown);  // 30 mm -> 24 mm
	// over-the-board view: straight down over the board's centre, the player's side at the bottom of the frame, eased
	const ATCBoard* TB = Board();
	if (TopShown > 0.f && TB)
	{
		const float S = FMath::SmoothStep(0.f, 1.f, TopShown);
		// (judge run 19: straight down, the king, queen and bishops were hard to tell apart; tilted TopViewTiltDeg towards
		// the player so their profiles read, the camera backed off along the player's side to keep the board centred)
		const float Tilt = FMath::DegreesToRadians(TopViewTiltDeg);
		const FVector TopLoc = TB->GetActorLocation() + FVector(0, 0, TopViewHeightCm) - Fwd * (TopViewHeightCm * FMath::Tan(Tilt));
		const FRotator TopRot(-(90.f - TopViewTiltDeg), Fwd.Rotation().Yaw, 0.f);
		Loc = FMath::Lerp(Loc, TopLoc, S);
		Rot = FQuat::Slerp(Rot.Quaternion(), TopRot.Quaternion(), S).Rotator();
		Focal = FMath::Lerp(Focal, TopViewFocalMm, S);
	}
	T->SetActorLocationAndRotation(Loc, Rot);
	if (Cine)
	{
		UCineCameraComponent* CC = Cine->GetCineCameraComponent();
		if (ViewBaseFocal > 0.f) CC->SetCurrentFocalLength(Focal);
		if (const ATCBoard* B = Board()) CC->FocusSettings.ManualFocusDistance = FVector::Dist(Loc, B->GetActorLocation());
	}
}

ATCBoard* ATCPlayerController::Board() const
{
	return Cast<ATCBoard>(UGameplayStatics::GetActorOfClass(GetWorld(), ATCBoard::StaticClass()));
}

UTCCoreClient* ATCPlayerController::Core() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UTCCoreClient>() : nullptr;
}

void ATCPlayerController::OnState(const FTCGameState& State, const FString& Reason)
{
	const UTCCoreClient* C = Core();
	const FString Seat = C && !C->GetMyColor().IsEmpty() ? C->GetMyColor() : TEXT("w");
	if (Seat == CameraFor) return;
	CameraFor = Seat;
	// one dressed seat: the board turns for Black (ATCGameMode::ApplySeat); -tcmirrorroom restores the moving camera
	const FName Tag = Seat == TEXT("b") && FParse::Param(FCommandLine::Get(), TEXT("tcmirrorroom")) ? TEXT("TC_Camera_Black") : TEXT("TC_Camera_White");
	TArray<AActor*> Cams;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), Tag, Cams);
	if (Cams.Num()) SetViewTargetWithBlend(Cams[0], Reason == TEXT("init") ? 0.f : 1.2f, VTBlend_EaseInOut, 2.f);
}

void ATCPlayerController::OnClick()
{
	float X, Y;
	if (!GetMousePosition(X, Y)) return;
	if (ATCHUD* H = Cast<ATCHUD>(GetHUD()); H && H->HandleClick(FVector2D(X, Y))) return;
	ATCBoard* B = Board();
	if (!B) return;
	FVector Origin, Dir;
	if (!DeprojectScreenPositionToWorld(X, Y, Origin, Dir) || FMath::IsNearlyZero(Dir.Z)) return;
	const float T = (B->SurfaceZ() - Origin.Z) / Dir.Z;
	if (T <= 0) return;
	const FString Sq = B->SquareAtWorld(Origin + Dir * T);
	if (Sq.IsEmpty()) return;
	// press on an own piece starts a drag (release on another square = move; release in place = select);
	// pressing elsewhere is the second click of click-to-move
	if (!B->BeginDrag(Sq)) B->ClickSquare(Sq);
}

bool ATCPlayerController::PointerOnBoard(FString& Square, FVector& World) const
{
	float X, Y;
	ATCBoard* B = Board();
	FVector Origin, Dir;
	if (!B || !GetMousePosition(X, Y) || !DeprojectScreenPositionToWorld(X, Y, Origin, Dir) || FMath::IsNearlyZero(Dir.Z)) return false;
	const float T = (B->SurfaceZ() - Origin.Z) / Dir.Z;
	if (T <= 0) return false;
	World = Origin + Dir * T;
	Square = B->SquareAtWorld(World);
	return true;
}

void ATCPlayerController::OnRelease()
{
	ATCBoard* B = Board();
	if (!B || !B->IsDragging()) return;
	FString Sq;
	FVector W;
	PointerOnBoard(Sq, W);
	if (B->EndDrag(Sq) == ETCClickResult::NeedsPromotion) { /* the HUD shows the promotion picker */ }
}

void ATCPlayerController::PlayerTick(float Dt)
{
	Super::PlayerTick(Dt);
	ApplyView(Dt);
	ATCBoard* B = Board();
	if (!B) return;
	FString Sq;
	FVector W;
	const bool bOn = PointerOnBoard(Sq, W);
	if (B->IsDragging() && bOn) B->UpdateDrag(W + FVector(0, 0, 0.f));
	B->SetHover(bOn ? Sq : FString());
}

void ATCPlayerController::OnKey(FKey Key)
{
	ATCBoard* B = Board();
	if (B && B->HasPendingPromotion())
	{
		const FString K = Key.GetFName().ToString().ToLower();
		if (K == TEXT("q") || K == TEXT("r") || K == TEXT("b") || K == TEXT("n")) B->ChoosePromotion(K);
		else if (Key == EKeys::Escape) B->ChoosePromotion(TEXT(""));
		return;
	}
	if (Key == EKeys::Tab && !bTypingCode)
	{
		if (ATCClipboard* Clip = Cast<ATCClipboard>(UGameplayStatics::GetActorOfClass(GetWorld(), ATCClipboard::StaticClass()))) Clip->Toggle();
		return;
	}
	if (bTypingCode)
	{
		if (Key == EKeys::BackSpace) JoinCode.LeftChopInline(1);
		else if (Key == EKeys::Enter) { bTypingCode = false; if (UTCCoreClient* C = Core()) C->JoinGame(JoinCode.ToUpper()); }
		else if (Key == EKeys::Escape) bTypingCode = false;
		else
		{
			const FString K = Key.GetFName().ToString();
			if (K.Len() == 1 && JoinCode.Len() < 11) JoinCode += K.ToUpper();
			else if (K == TEXT("Hyphen") || K == TEXT("Subtract")) JoinCode += TEXT("-");
			static const TMap<FString, FString> Digits = {{TEXT("Zero"), TEXT("0")}, {TEXT("One"), TEXT("1")}, {TEXT("Two"), TEXT("2")}, {TEXT("Three"), TEXT("3")}, {TEXT("Four"), TEXT("4")}, {TEXT("Five"), TEXT("5")}, {TEXT("Six"), TEXT("6")}, {TEXT("Seven"), TEXT("7")}, {TEXT("Eight"), TEXT("8")}, {TEXT("Nine"), TEXT("9")}};
			if (const FString* D = Digits.Find(K)) JoinCode += *D;
		}
		return;
	}
	if (ATCHUD* H = Cast<ATCHUD>(GetHUD()); H && H->IsReviewOpen())
	{
		// review: arrows step through the moves, Home/End jump, Escape leaves the review
		if (Key == EKeys::Left) { H->PressButton(TEXT("rv_prev")); return; }
		if (Key == EKeys::Right) { H->PressButton(TEXT("rv_next")); return; }
		if (Key == EKeys::Home) { H->PressButton(TEXT("rv_first")); return; }
		if (Key == EKeys::End) { H->PressButton(TEXT("rv_last")); return; }
		if (Key == EKeys::Escape) { H->PressButton(TEXT("rv_exit")); return; }
	}
	if (Key == EKeys::V) { ToggleTopView(); return; }
	if (Key == EKeys::Escape && B) B->ClearSelection();
}

// ─────────────────────────────── HUD ───────────────────────────────

// reference UI style: typewriter caps, dark translucent plates, thin warm borders, hover highlight

UFont* ATCHUD::UiFont(ETCUiFont Which)
{
	// The reference's UI: thin monospace capitals for section titles (Courier Prime), a clean sans for everything read
	// in play (Lato Light/Regular). All OFL, imported by the level builder into /Game/TownChess/Fonts (always cooked).
	static const TCHAR* Faces[] = {TEXT("/Game/TownChess/Fonts/F_TC_Sans_Face.F_TC_Sans_Face"),
	                               TEXT("/Game/TownChess/Fonts/F_TC_SansLight_Face.F_TC_SansLight_Face"),
	                               TEXT("/Game/TownChess/Fonts/F_TC_Title_Face.F_TC_Title_Face")};
	const int32 I = static_cast<int32>(Which);
	if (Fonts.Num() < 3) Fonts.SetNum(3);
	if (!Fonts[I])
	{
		UFontFace* Face = LoadObject<UFontFace>(nullptr, Faces[I]);
		for (TActorIterator<ATCClipboard> It(GetWorld()); It && !Face; ++It) Face = It->FormFace;  // older levels
		if (Face)
		{
			UFont* F = NewObject<UFont>(this);
			F->FontCacheType = EFontCacheType::Runtime;
			F->LegacyFontSize = 22;
			FTypefaceEntry& E = F->GetMutableInternalCompositeFont().DefaultTypeface.Fonts.AddDefaulted_GetRef();
			E.Name = TEXT("Regular");
			E.Font = FFontData(Face);
			Fonts[I] = F;
		}
	}
	return Fonts[I] ? Fonts[I].Get() : GEngine->GetMediumFont();
}

float ATCHUD::Ui() const { return Canvas ? FMath::Clamp(Canvas->ClipY / 1080.f, 0.6f, 2.5f) : 1.f; }

float ATCHUD::TextWidth(const FString& S, float Scale, ETCUiFont Which)
{
	float W = 0, H = 0;
	Canvas->TextSize(UiFont(Which), S, W, H, Scale * Ui(), Scale * Ui());
	return W;
}

void ATCHUD::Text(const FString& S, float X, float Y, const FLinearColor& C, float Scale, bool bCenter, ETCUiFont Which)
{
	UFont* F = UiFont(Which);
	const float Sc = Scale * Ui();
	const float W = bCenter ? TextWidth(S, Scale, Which) : 0.f;
	FCanvasTextItem Item(FVector2D(X - W * 0.5f, Y), FText::FromString(S), F, C);
	Item.Scale = FVector2D(Sc, Sc);
	Item.EnableShadow(FLinearColor(0, 0, 0, 0.7f), FVector2D(1, 1));
	Canvas->DrawItem(Item);
}

void ATCHUD::Plate(float X, float Y, float W, float H, float Alpha, float BorderAlpha, const FLinearColor& Fill)
{
	DrawRect(FLinearColor(Fill.R, Fill.G, Fill.B, Alpha), X, Y, W, H);
	// C21 (judge run 18 fix 8): the reference's cards are scuffed dark glass: dust haze, specks and hairline scratches
	// (ue5/tools/textures/hud_wear.py), tiled at 256 UI px and offset by the panel's position; under the text
	if (UTexture2D* Grit = UiTexture(TEXT("T_HudGrit")))
	{
		const float T = 256.f * Ui();
		DrawTexture(Grit, X, Y, W, H, X / T, Y / T, W / T, H / T, FLinearColor(1.f, 1.f, 1.f, FMath::Min(Alpha * 1.8f, 0.95f)));
	}
	if (BorderAlpha <= 0.f) return;
	const FLinearColor B(0.62f, 0.55f, 0.42f, BorderAlpha);
	DrawRect(B, X, Y, W, 1.f); DrawRect(B, X, Y + H - 1.f, W, 1.f); DrawRect(B, X, Y, 1.f, H); DrawRect(B, X + W - 1.f, Y, 1.f, H);
}

bool ATCHUD::Hovered(float X, float Y, float W, float H) const
{
	float Mx = -1, My = -1;
	if (const APlayerController* PC = GetOwningPlayerController()) PC->GetMousePosition(Mx, My);
	return Mx >= X && Mx <= X + W && My >= Y && My <= Y + H;
}

void ATCHUD::Button(const FString& Id, const FString& Label, float X, float Y, float W, ETCButton Style, const TCHAR* Icon)
{
	const float U = Ui();
	const FVector2D Size(W * U, 38.f * U);
	const bool bHover = Hovered(X, Y, Size.X, Size.Y);
	FLinearColor Ink(0.84f, 0.80f, 0.72f);
	switch (Style)
	{
	case ETCButton::Plain:    // the reference's quiet list (Offer Draw / Resign, menu rows): text only, a faint plate on hover
		if (bHover) Plate(X, Y, Size.X, Size.Y, 0.45f, 0.25f);
		break;
	case ETCButton::Boxed:    // selected row / option
		Plate(X, Y, Size.X, Size.Y, bHover ? 0.8f : 0.6f, bHover ? 0.8f : 0.45f, FLinearColor(0.02f, 0.018f, 0.015f));
		break;
	case ETCButton::Primary:  // "Find Match": filled bronze with a warm border
		Plate(X, Y, Size.X, Size.Y, bHover ? 0.95f : 0.85f, 0.9f, bHover ? FLinearColor(0.24f, 0.17f, 0.09f) : FLinearColor(0.17f, 0.12f, 0.065f));
		Ink = FLinearColor(0.95f, 0.88f, 0.74f);
		break;
	case ETCButton::Action:   // the reference's in-game list: each row its own dark translucent plate, an icon at the left
		Plate(X, Y, Size.X, Size.Y, bHover ? 0.7f : 0.48f, bHover ? 0.5f : 0.13f, FLinearColor(0.02f, 0.018f, 0.016f));
		break;
	}
	if (bHover) Ink = FLinearColor(1.f, 0.94f, 0.82f);
	const float Ty = Y + 4.f * U;  // Lato's line box is tall: centre the caps in the 38 px row
	float Tx = X + 12.f * U;
	if (UTexture2D* T = Icon ? UiTexture(Icon) : nullptr)
	{
		const float Is = 22.f * U;
		DrawTexture(T, X + 11.f * U, Y + (Size.Y - Is) * 0.5f, Is, Is, 0, 0, 1, 1, FLinearColor(Ink.R, Ink.G, Ink.B, 0.9f));
		Tx = X + 11.f * U + Is + 12.f * U;
	}
	if (Style == ETCButton::Primary) Text(Label, X + Size.X * 0.5f, Ty, Ink, 0.95f, true);
	else Text(Label, Tx, Ty, Ink, 0.9f);
	Buttons.Add({Id, Label, FVector2D(X, Y), Size});
}

TArray<FString> ATCHUD::GetVisibleButtons() const
{
	TArray<FString> Out;
	for (const FButton& B : Buttons) Out.Add(B.Id);
	return Out;
}

bool ATCHUD::HandleClick(const FVector2D& Pos)
{
	// topmost first (the settings panel is drawn last, over the menu/game buttons)
	for (int32 i = Buttons.Num() - 1; i >= 0; --i)
	{
		const FButton& B = Buttons[i];
		if (bShowSettings && !B.Id.StartsWith(TEXT("set_"))) continue;
		if (Pos.X >= B.Pos.X && Pos.X <= B.Pos.X + B.Size.X && Pos.Y >= B.Pos.Y && Pos.Y <= B.Pos.Y + B.Size.Y) { PressButton(B.Id); return true; }
	}
	return bShowSettings;  // while the panel is open, a click elsewhere never reaches the board
}

void ATCHUD::OnRejected(const FString& Reason) { Toast = FString::Printf(TEXT("The move was refused: %s"), *Reason); ToastUntil = FPlatformTime::Seconds() + 3.5; }
void ATCHUD::OnError(const FString& Message) { Toast = Message; ToastUntil = FPlatformTime::Seconds() + 3.5; }

UTexture2D* ATCHUD::Portrait(const FString& OpponentId)
{
	// headshots made by ue5/tools/portraits.ps1 (captured in game, cropped and graded), imported by the level builder
	// into /Game/TownChess/UI (always cooked); missing ones fall back to a monogram
	if (OpponentId.IsEmpty()) return nullptr;
	return UiTexture(TEXT("T_Portrait_") + OpponentId);
}

UTexture2D* ATCHUD::UiTexture(const FString& Name)
{
	if (const TObjectPtr<UTexture2D>* Hit = Portraits.Find(Name)) return Hit->Get();
	UTexture2D* T = LoadObject<UTexture2D>(nullptr, *FString::Printf(TEXT("/Game/TownChess/UI/%s.%s"), *Name, *Name), nullptr, LOAD_Quiet | LOAD_NoWarn);
	Portraits.Add(Name, T);
	return T;
}

FString ATCHUD::LookName(const FString& Look)
{
	if (Look == TEXT("bare") || Look.IsEmpty()) return TEXT("Bare");
	TArray<FString> P;
	Look.ParseIntoArray(P, TEXT("+"));
	for (FString& S : P) S = S.Left(1).ToUpper() + S.Mid(1);
	return FString::Join(P, TEXT(" + "));
}

FString ATCHUD::OpponentName(const FString& Id)
{
	return Id == TEXT("annotator") ? TEXT("The Annotator") : TEXT("The Patient");
}

void ATCHUD::PressButton(const FString& Id)
{
	UTCCoreClient* C = GetGameInstance()->GetSubsystem<UTCCoreClient>();
	ATCPlayerController* PC = Cast<ATCPlayerController>(GetOwningPlayerController());
	ATCBoard* B = PC ? PC->Board() : nullptr;
	if (Id == TEXT("level"))
	{
		const TArray<FTCAiLevel>& L = C->GetAiLevels();
		const int32 I = L.IndexOfByPredicate([&](const FTCAiLevel& X) { return X.Id == Level; });
		if (L.Num()) Level = L[(I + 1) % L.Num()].Id;
	}
	else if (Id == TEXT("opponent"))
	{
		if (ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>())
		{
			GM->ApplyOpponent(GM->GetOpponent() == TEXT("caged") ? TEXT("annotator") : TEXT("caged"));
		}
	}
	else if (Id == TEXT("look"))
	{
		if (ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>())
		{
			// the reference's HAND CUSTOMIZATION: skins (bare, dirty, scarred) and accessories (sleeves, watch)
			static const TCHAR* Looks[] = {TEXT("dirty+sleeves+watch"), TEXT("bare"), TEXT("dirty"), TEXT("scarred"), TEXT("tattooed"),
			                               TEXT("gloves"), TEXT("sleeves"), TEXT("watch"), TEXT("gloves+sleeves")};
			constexpr int32 N = UE_ARRAY_COUNT(Looks);
			int32 I = 0;
			for (int32 k = 0; k < N; ++k) if (GM->GetPlayerLook() == Looks[k]) I = k;
			GM->ApplyPlayerLook(Looks[(I + 1) % N]);
		}
	}
	else if (Id == TEXT("topview") && PC) PC->ToggleTopView();
	else if (Id == TEXT("settings")) bShowSettings = !bShowSettings;
	else if (Id == TEXT("set_close")) bShowSettings = false;
	else if (Id == TEXT("set_vol"))
	{
		if (ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>())
		{
			const float V = GM->GetVolume();
			GM->SetVolume(V >= 0.99f ? 0.f : FMath::Min(1.f, FMath::RoundToFloat(V * 4.f + 1.f) / 4.f));  // 0, 25 .. 100 %
		}
	}
	else if (Id == TEXT("set_quality"))
	{
		if (ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>())
		{
			static const TCHAR* Qs[] = {TEXT("auto"), TEXT("medium"), TEXT("high"), TEXT("epic")};
			int32 I = 0;
			for (int32 k = 0; k < 4; ++k) if (GM->GetQuality() == Qs[k]) I = k;
			GM->SetQuality(Qs[(I + 1) % 4]);
		}
	}
	else if (Id == TEXT("set_view") && PC)
	{
		const float V = PC->GetViewHeight();
		PC->SetViewHeight(V < 0.3f ? 0.6f : V < 0.8f ? 1.f : 0.f);
	}
	else if (Id == TEXT("tc")) TimeControl = TimeControl == TEXT("5+0") ? TEXT("10+0") : TimeControl == TEXT("10+0") ? TEXT("untimed") : TimeControl == TEXT("untimed") ? TEXT("3+2") : TEXT("5+0");
	else if (Id == TEXT("cpu_w")) C->CreateAiGame(Level, TEXT("w"), TimeControl);
	else if (Id == TEXT("cpu_b")) C->CreateAiGame(Level, TEXT("b"), TimeControl);
	else if (Id == TEXT("private")) C->CreatePrivate(TimeControl == TEXT("untimed") ? TEXT("10+0") : TimeControl);
	else if (Id == TEXT("casual")) C->FindMatch(TimeControl == TEXT("untimed") ? TEXT("5+0") : TimeControl, false);
	else if (Id == TEXT("join") && PC) { PC->bTypingCode = true; PC->JoinCode = TEXT("GAME-"); }
	else if (Id == TEXT("offer")) C->OfferDraw();
	else if (Id == TEXT("accept")) C->AcceptDraw();
	else if (Id == TEXT("decline")) C->DeclineDraw();
	else if (Id == TEXT("claim")) C->ClaimDraw();
	else if (Id == TEXT("resign")) { if (bConfirmResign) { C->Resign(); bConfirmResign = false; } else bConfirmResign = true; }
	else if (Id == TEXT("rematch")) { if (bReview && B) B->EndReview(); bReview = false; C->Rematch(); }
	else if (Id == TEXT("leave")) { if (bReview && B) B->EndReview(); bReview = false; C->LeaveGame(); }
	else if (Id == TEXT("review"))
	{
		bReview = true;
		ReviewGameId = C->GetState().Id;
		ReviewPly = C->GetState().History.Num();  // open on the final position: the board does not jump
		ReviewShownPly = -1;
		C->RequestReview();
	}
	else if (Id == TEXT("rv_exit")) { bReview = false; ReviewShownPly = -1; if (B) B->EndReview(); }
	else if (Id.StartsWith(TEXT("rv_")) && bReview)
	{
		const int32 N = C->GetReviewStatus() == TEXT("ready") ? C->GetReview().Plies.Num() : C->GetState().History.Num();
		if (Id == TEXT("rv_prev")) ReviewPly = ReviewPly - 1;
		else if (Id == TEXT("rv_next")) ReviewPly = ReviewPly + 1;
		else if (Id == TEXT("rv_first")) ReviewPly = 0;
		else if (Id == TEXT("rv_last")) ReviewPly = N;
		else if (Id == TEXT("rv_retry")) C->RequestReview();
		else if (Id.StartsWith(TEXT("rv_ply_"))) ReviewPly = FCString::Atoi(*Id.RightChop(7));
		ReviewPly = FMath::Clamp(ReviewPly, 0, N);
		SyncReviewBoard(C, B);
	}
	else if (Id.StartsWith(TEXT("promo_")) && B) B->ChoosePromotion(Id.RightChop(6));
	if (Id != TEXT("resign")) bConfirmResign = false;
}

void ATCHUD::DrawHUD()
{
	Super::DrawHUD();
	DrawUi();
}

void ATCHUD::DrawToRenderTarget(UTextureRenderTarget2D* Target)
{
	if (!Target) return;
	UCanvas* const ViewportCanvas = Canvas;
	UCanvas* RtCanvas = nullptr;
	FVector2D Size;
	FDrawToRenderTargetContext Ctx;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(this, Target, RtCanvas, Size, Ctx);  // draws over, no clear
	Canvas = RtCanvas;
	if (Canvas) DrawUi();
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(this, Ctx);
	Canvas = ViewportCanvas;
}

void ATCHUD::DrawUi()
{
	if (!bCmdRead) { bShowSettings = FParse::Param(FCommandLine::Get(), TEXT("tcshowsettings")); bCmdRead = true; }  // screenshots
	Buttons.Reset();
	UTCCoreClient* C = GetGameInstance()->GetSubsystem<UTCCoreClient>();
	if (!C) return;
	if (!bBound) { C->OnMoveRejected.AddDynamic(this, &ATCHUD::OnRejected); C->OnError.AddDynamic(this, &ATCHUD::OnError); bBound = true; }
	if (C->HasGame() && C->GetState().Status != TEXT("waiting")) DrawGame(C); else DrawMenu(C);
	if (bShowSettings) DrawSettings();
	if (FPlatformTime::Seconds() < ToastUntil) Text(Toast, Canvas->ClipX * 0.5f, Canvas->ClipY - 104.f * Ui(), FLinearColor(0.95f, 0.35f, 0.25f), 1.0f, true);
	if (C->GetConnection() != ETCConnection::Welcomed)
	{
		const ATCGameMode* GM = Cast<ATCGameMode>(UGameplayStatics::GetGameMode(this));
		Text(FString::Printf(TEXT("connecting to %s..."), GM ? *GM->GetServerLabel() : TEXT("core")), Canvas->ClipX * 0.5f, Canvas->ClipY - 40.f, FLinearColor(0.7f, 0.7f, 0.65f), 0.9f, true);
	}
}

void ATCHUD::DrawSettings()
{
	// the reference's quiet panel style: monospace title, label + value boxes that cycle on click, a primary Close
	const float U = Ui(), Wp = 460.f * U, Hp = 330.f * U, X = (Canvas->ClipX - Wp) * 0.5f, Y = (Canvas->ClipY - Hp) * 0.5f;
	const ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>();
	const ATCPlayerController* PC = Cast<ATCPlayerController>(GetOwningPlayerController());
	Plate(X, Y, Wp, Hp, 0.85f, 0.4f);
	Text(TEXT("SETTINGS"), X + 28.f * U, Y + 22.f * U, FLinearColor(0.9f, 0.86f, 0.78f), 1.2f, false, ETCUiFont::Title);
	const FLinearColor Dim(0.6f, 0.56f, 0.5f);
	float Ry = Y + 82.f * U;
	const auto Row = [&](const FString& Id, const FString& Label, const FString& Value)
	{
		Text(Label, X + 30.f * U, Ry + 4.f * U, Dim, 0.85f);
		Button(Id, Value, X + 200.f * U, Ry, 230.f, ETCButton::Boxed);
		Ry += 46.f * U;
	};
	if (GM)
	{
		Row(TEXT("set_vol"), TEXT("Volume"), FString::Printf(TEXT("%d%%"), FMath::RoundToInt(GM->GetVolume() * 100.f)));
		const FString Q = GM->GetQuality();
		Row(TEXT("set_quality"), TEXT("Graphics"), Q == TEXT("auto") ? TEXT("Auto (best for this GPU)") : Q.Left(1).ToUpper() + Q.Mid(1));
	}
	if (PC)
	{
		const float V = PC->GetViewHeight();
		Row(TEXT("set_view"), TEXT("View height"), V < 0.3f ? TEXT("Low (over the table)") : V < 0.8f ? TEXT("Medium") : TEXT("High (above the board)"));
	}
	Button(TEXT("set_close"), TEXT("Close"), X + (Wp - 220.f * U) * 0.5f, Y + Hp - 62.f * U, 220.f, ETCButton::Primary);
}

void ATCHUD::DrawMenu(UTCCoreClient* C)
{
	// the reference's FIND A GAME panel: a monospace title, a quiet list of modes, one filled primary button, the clock row
	const float U = Ui(), X = 80.f * U, Y0 = 170.f * U, Step = 44.f * U, W = 350.f;  // "Sleeves + Watch" fits
	const FLinearColor Dim(0.6f, 0.56f, 0.5f);
	Plate(X - 30.f * U, Y0 - 110.f * U, (W + 60.f) * U, 660.f * U, 0.62f, 0.0f);
	Text(TEXT("FIND A GAME"), X, Y0 - 80.f * U, FLinearColor(0.9f, 0.86f, 0.78f), 1.3f, false, ETCUiFont::Title);
	if (C->HasGame() && C->GetState().Status == TEXT("waiting"))
	{
		Text(TEXT("Your table"), X, Y0, Dim, 0.8f);
		Text(C->GetState().Id, X, Y0 + 24.f * U, FLinearColor(0.95f, 0.9f, 0.78f), 1.3f, false, ETCUiFont::Title);
		Text(TEXT("waiting for an opponent..."), X, Y0 + 64.f * U, Dim, 0.85f, false, ETCUiFont::SansLight);
		Button(TEXT("leave"), TEXT("Leave table"), X, Y0 + 110.f * U, W, ETCButton::Boxed);
		return;
	}
	FString LevelLabel = Level;
	for (const FTCAiLevel& L : C->GetAiLevels()) if (L.Id == Level) LevelLabel = L.Label;
	const ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>();
	const ATCPlayerController* PC = Cast<ATCPlayerController>(GetOwningPlayerController());
	float Y = Y0;
	Button(TEXT("casual"), TEXT("Casual"), X, Y, W, ETCButton::Boxed); Y += Step;
	Button(TEXT("private"), TEXT("Private Match"), X, Y, W, ETCButton::Plain); Y += Step;
	Button(TEXT("join"), PC && PC->bTypingCode ? FString::Printf(TEXT("Code: %s_   (Enter)"), *PC->JoinCode) : TEXT("Join by Code"), X, Y, W, ETCButton::Plain); Y += Step;
	Button(TEXT("cpu_w"), TEXT("Play vs AI  (White)"), X, Y, W, ETCButton::Plain); Y += Step;
	Button(TEXT("cpu_b"), TEXT("Play vs AI  (Black)"), X, Y, W, ETCButton::Plain); Y += Step * 1.35f;
	Button(TEXT("casual"), TEXT("Find Match"), X, Y, W, ETCButton::Primary); Y += Step * 1.6f;
	// options: label on the left, the value in a small box that cycles on click
	const auto Option = [&](const FString& Id, const FString& Label, const FString& Value)
	{
		Text(Label, X + 12.f * U, Y + 4.f * U, Dim, 0.85f);
		Button(Id, Value, X + 160.f * U, Y, W - 160.f, ETCButton::Boxed);
		Y += Step;
	};
	Option(TEXT("tc"), TEXT("Time Control"), TimeControl == TEXT("untimed") ? TEXT("Untimed") : TimeControl.Replace(TEXT("+"), TEXT(" + ")));
	Option(TEXT("level"), TEXT("Strength"), LevelLabel);
	if (GM) Option(TEXT("opponent"), TEXT("Opponent"), OpponentName(GM->GetOpponent()));
	if (GM) Option(TEXT("look"), TEXT("Hands"), LookName(GM->GetPlayerLook()));
	Y += Step * 0.3f;
	Button(TEXT("settings"), TEXT("Settings"), X, Y, W, ETCButton::Plain);
	// credits (docs/FREE_ASSETS.md): every third-party asset is free; licences in the repository
	Text(TEXT("Free assets: Poly Haven (CC0), MetaHuman (Epic), Lato / Courier Prime / Patrick Hand (OFL), Stockfish (GPL, separate engine)"),
		30.f * U, Canvas->ClipY - 34.f * U, FLinearColor(0.45f, 0.42f, 0.38f, 0.8f), 0.62f, false, ETCUiFont::SansLight);
}

void ATCHUD::DrawGame(UTCCoreClient* C)
{
	const FTCGameState& S = C->GetState();
	if (bReview && (S.Id != ReviewGameId || !S.IsFinished()))
	{
		bReview = false;
		ReviewShownPly = -1;
		if (ATCPlayerController* P = Cast<ATCPlayerController>(GetOwningPlayerController()); P && P->Board()) P->Board()->EndReview();
	}
	const FString Me = C->GetMyColor();
	const FString Them = Me == TEXT("w") ? TEXT("b") : TEXT("w");
	const FTCPlayer& MeP = Me == TEXT("w") ? S.White : S.Black;
	const FTCPlayer& ThemP = Me == TEXT("w") ? S.Black : S.White;
	const FLinearColor Ink(0.9f, 0.86f, 0.78f), Dim(0.6f, 0.56f, 0.5f);
	const float U = Ui();
	// player plates as in the reference: a dark translucent card (name, rating), the clock in thin numerals under it
	const auto PlayerPlate = [&](const FTCPlayer& P, const FString& Col, float X, bool bRight)
	{
		const ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>();
		const FString Name = P.AiLevel.IsEmpty() ? P.Username : OpponentName(GM ? GM->GetOpponent() : FString());
		FString Sub = Col == TEXT("w") ? TEXT("White") : TEXT("Black");
		if (P.Rating >= 0) Sub += FString::Printf(TEXT("   %d"), P.Rating);
		if (!P.AiLevel.IsEmpty()) Sub += TEXT("   ") + P.AiLevel;
		// a portrait at the card's left, as in the reference: the opponent's headshot (captured from the game), or a
		// monogram tile for a human player
		const float Pic = 62.f * U, Pad = 6.f * U, Tx = Pic + 2.f * Pad + 8.f * U;
		const float W = FMath::Max(230.f * U, FMath::Max(TextWidth(Name, 0.95f), TextWidth(Sub, 0.78f, ETCUiFont::SansLight) + 58.f * U) + Tx + 18.f * U);  // + room for the trace
		const float Bx = bRight ? X - W : X;
		Plate(Bx, 22.f * U, W, 74.f * U, 0.62f, 0.3f);  // the reference's card: dark glass with a thin warm outline
		// opponents: their headshot; the local player: the generated intake photo (patient_card.py, C13); a human
		// opponent online keeps the monogram
		UTexture2D* Face = !P.AiLevel.IsEmpty() ? Portrait(GM ? GM->GetOpponent() : FString()) : (Col == Me ? Portrait(TEXT("player")) : nullptr);
		if (Face)
		{
			DrawTexture(Face, Bx + Pad, 22.f * U + Pad, Pic, Pic, 0, 0, 1, 1, FLinearColor::White);
			// C21: an old, handled photo: tide-line stain, foxing, a crease, rubbed corners (hud_wear.py)
			if (UTexture2D* Stain = UiTexture(TEXT("T_CardStain"))) DrawTexture(Stain, Bx + Pad, 22.f * U + Pad, Pic, Pic, 0, 0, 1, 1, FLinearColor(1.f, 1.f, 1.f, 0.9f));
			// the tile's own hairline frame, as in the reference
			const FLinearColor Fr(0.62f, 0.55f, 0.42f, 0.5f);
			const float Fx = Bx + Pad, Fy = 22.f * U + Pad;
			DrawRect(Fr, Fx, Fy, Pic, 1.f); DrawRect(Fr, Fx, Fy + Pic - 1.f, Pic, 1.f);
			DrawRect(Fr, Fx, Fy, 1.f, Pic); DrawRect(Fr, Fx + Pic - 1.f, Fy, 1.f, Pic);
		}
		else
		{
			DrawRect(FLinearColor(0.06f, 0.055f, 0.05f, 0.9f), Bx + Pad, 22.f * U + Pad, Pic, Pic);
			Text(Name.Left(1).ToUpper(), Bx + Pad + Pic * 0.5f, 22.f * U + Pad + 12.f * U, Dim, 1.5f, true, ETCUiFont::Title);
		}
		Text(Name, Bx + Tx, 28.f * U, Ink, 0.95f);
		Text(Sub, Bx + Tx, 57.f * U, Dim, 0.78f, false, ETCUiFont::SansLight);
		// the reference's small voice/heartbeat trace after the rating: a row of thin bars, taller in the middle
		{
			const float Wx = Bx + Tx + TextWidth(Sub, 0.78f, ETCUiFont::SansLight) + 14.f * U, Wy = 68.f * U;
			const float Room = Bx + W - 12.f * U - Wx;
			const int32 Bars = FMath::Clamp(FMath::FloorToInt(Room / (3.f * U)), 0, 16);
			for (int32 i = 0; i < Bars; ++i)
			{
				const float T = Bars > 1 ? float(i) / (Bars - 1) : 0.5f;
				const float Env = FMath::Sin(T * PI);
				const float Hh = FMath::Max(1.f, (1.5f + 9.f * Env * (0.45f + 0.55f * FMath::Abs(FMath::Sin(i * 2.3f + (Col == TEXT("w") ? 0.f : 1.7f))))) * U);
				DrawRect(FLinearColor(0.75f, 0.69f, 0.58f, 0.75f), Wx + i * 3.f * U, Wy - Hh * 0.5f, FMath::Max(1.f, 1.2f * U), Hh);
			}
		}
		const bool bRun = S.IsActive() && S.Turn == Col;
		if (S.IsTimed()) Text(ClockText(C->GetDisplayClockMs(Col)), Bx + W * 0.5f, 104.f * U, bRun ? FLinearColor(1.f, 0.95f, 0.85f) : Dim, 1.9f, true, ETCUiFont::SansLight);
	};
	PlayerPlate(MeP, Me, 30.f * U, false);
	PlayerPlate(ThemP, Them, Canvas->ClipX - 30.f * U, true);

	FString Status;
	ATCPlayerController* PC = Cast<ATCPlayerController>(GetOwningPlayerController());
	ATCBoard* B = PC ? PC->Board() : nullptr;
	if (S.IsFinished()) Status = ResultText(S, Me);
	else if (B && B->IsAwaitingCore()) Status = TEXT("...");
	else if (C->IsMyTurn()) Status = TEXT("Your move");
	else if (ThemP.AiLevel.IsEmpty()) Status = TEXT("Opponent to move");
	else
	{
		const ATCGameMode* GM = GetWorld()->GetAuthGameMode<ATCGameMode>();
		Status = GM && GM->GetOpponent() == TEXT("annotator") ? TEXT("The Annotator is writing...") : TEXT("The patient is thinking...");
	}
	bool bCheck = false;
	for (const FTCGameEvent& E : S.LastEvents) if (E.Type == TEXT("check") && S.IsActive()) bCheck = true;
	if (S.IsFinished() && bReview)
	{
		DrawReview(C, B);
	}
	else if (S.IsFinished())
	{
		// the reference's end card: a large red title, a quiet line under it
		const bool bMate = S.Status == TEXT("checkmate");
		Text(bMate ? TEXT("CHECKMATE") : S.Status.ToUpper(), Canvas->ClipX * 0.5f, Canvas->ClipY * 0.36f, FLinearColor(0.75f, 0.1f, 0.07f), 2.6f, true, ETCUiFont::Title);
		Text(Status, Canvas->ClipX * 0.5f, Canvas->ClipY * 0.36f + 64.f * U, Ink, 1.1f, true);
	}
	else
	{
		if (bCheck) Text(TEXT("CHECK"), Canvas->ClipX * 0.5f, Canvas->ClipY - 100.f * U, FLinearColor(0.8f, 0.16f, 0.1f), 1.2f, true, ETCUiFont::Title);
		Text(Status, Canvas->ClipX * 0.5f, Canvas->ClipY - 62.f * U, Ink, 0.95f, true, ETCUiFont::SansLight);
	}
	// the opening and the moves live on the clipboard (Tab), not across the top of the screen
	if (!S.OpeningName.IsEmpty() && bScreenRecord) Text(FString::Printf(TEXT("%s  %s"), *S.OpeningEco, *S.OpeningName), Canvas->ClipX * 0.5f, 64.f * U, Dim, 0.85f, true);
	Text(TEXT("Tab   game record"), Canvas->ClipX - 30.f * U - TextWidth(TEXT("Tab   game record"), 0.75f), Canvas->ClipY - 40.f * U, FLinearColor(0.55f, 0.52f, 0.47f, 0.85f), 0.75f, false, ETCUiFont::SansLight);
	if (S.Disconnected.Contains(Them)) Text(TEXT("Opponent disconnected - waiting"), Canvas->ClipX * 0.5f, 120.f * U, FLinearColor(0.9f, 0.6f, 0.3f), 0.9f, true);

	// the reference's quiet action list at the left, mid height
	const float AX = 26.f * U, Step = 40.f * U, AW = 196.f;
	float Y = Canvas->ClipY * 0.42f;
	if (S.IsActive())
	{
		if (!S.DrawOfferBy.IsEmpty() && S.DrawOfferBy != Me)
		{
			Text(TEXT("Your opponent offers a draw"), AX + 12.f * U, Y, Ink, 0.85f); Y += 30.f * U;
			Button(TEXT("accept"), TEXT("Accept Draw"), AX, Y, AW, ETCButton::Boxed); Y += Step;
			Button(TEXT("decline"), TEXT("Decline"), AX, Y, AW); Y += Step * 1.3f;
		}
		else { Button(TEXT("offer"), S.DrawOfferBy == Me ? TEXT("Draw Offered") : TEXT("Offer Draw"), AX, Y, AW, ETCButton::Action, TEXT("T_Icon_draw")); Y += Step * 1.15f; }
		if (!S.ClaimableDraw.IsEmpty() && C->IsMyTurn()) { Button(TEXT("claim"), FString::Printf(TEXT("Claim Draw (%s)"), *S.ClaimableDraw), AX, Y, AW, ETCButton::Boxed); Y += Step; }
		Button(TEXT("resign"), bConfirmResign ? TEXT("Click again to resign") : TEXT("Resign"), AX, Y, AW, bConfirmResign ? ETCButton::Boxed : ETCButton::Action, bConfirmResign ? nullptr : TEXT("T_Icon_resign"));
		Y += Step * 1.15f;
		Button(TEXT("settings"), TEXT("Settings"), AX, Y, AW, ETCButton::Action, TEXT("T_Icon_settings"));
		Y += Step * 1.15f;
		Button(TEXT("topview"), PC && PC->IsTopView() ? TEXT("Seat View (V)") : TEXT("Board View (V)"), AX, Y, AW, ETCButton::Action, TEXT("T_Icon_view"));
	}
	else if (S.IsFinished() && !bReview)
	{
		const float Cx = Canvas->ClipX * 0.5f - 130.f * U, Cy = Canvas->ClipY * 0.36f + 110.f * U;
		Button(TEXT("rematch"), S.RematchOfferBy.IsEmpty() ? TEXT("Rematch") : (S.RematchOfferBy == Me ? TEXT("Rematch offered") : TEXT("Accept Rematch")), Cx, Cy, 260.f, ETCButton::Primary);
		Button(TEXT("review"), TEXT("Game Review"), Cx, Cy + Step * 1.2f, 260.f, ETCButton::Boxed);
		Button(TEXT("leave"), TEXT("Leave Table"), Cx, Cy + Step * 2.4f, 260.f, ETCButton::Boxed);
	}
	if (bReview && (!S.IsFinished() || S.Id != ReviewGameId)) { bReview = false; ReviewShownPly = -1; }  // another game (rematch accepted, joined)
	if (B && B->HasPendingPromotion())
	{
		// the reference's PROMOTION card: title, "Choose a piece:", four square choices
		const float Bw = 92.f * U, Gap = 10.f * U, Cw = 4.f * Bw + 3.f * Gap + 40.f * U;
		const float Cx = Canvas->ClipX * 0.5f - Cw * 0.5f, Cy = Canvas->ClipY * 0.42f;
		Plate(Cx, Cy, Cw, 150.f * U, 0.78f, 0.4f);
		Text(TEXT("PROMOTION"), Cx + 20.f * U, Cy + 14.f * U, Ink, 1.1f, false, ETCUiFont::Title);
		Text(TEXT("Choose a piece:"), Cx + 20.f * U, Cy + 50.f * U, Dim, 0.8f, false, ETCUiFont::SansLight);
		const TCHAR* Ids[] = {TEXT("promo_q"), TEXT("promo_r"), TEXT("promo_b"), TEXT("promo_n")};
		const TCHAR* Names[] = {TEXT("Queen"), TEXT("Rook"), TEXT("Bishop"), TEXT("Knight")};
		for (int32 k = 0; k < 4; ++k) Button(Ids[k], Names[k], Cx + 20.f * U + k * (Bw + Gap), Cy + 84.f * U, 92.f, ETCButton::Boxed);
	}
}

// ─────────────────────────────── post-game review ───────────────────────────────

namespace
{
	/** White's win percent 0..100 for a review evaluation (Lichess's curve, the same as the core's accuracy). */
	float WhiteWinPercent(const FString& Kind, int32 Value, const FString& Fen)
	{
		if (Kind == TEXT("mate"))
		{
			if (Value == 0) return Fen.Contains(TEXT(" w ")) ? 0.f : 100.f;  // the side to move is checkmated
			return Value > 0 ? 100.f : 0.f;
		}
		const float Cp = FMath::Clamp(static_cast<float>(Value), -1000.f, 1000.f);
		return 50.f + 50.f * (2.f / (1.f + FMath::Exp(-0.00368208f * Cp)) - 1.f);
	}

	FString EvalText(const FString& Kind, int32 Value, const FString& Fen)
	{
		if (Kind == TEXT("mate"))
		{
			if (Value == 0) return Fen.Contains(TEXT(" w ")) ? TEXT("0-1") : TEXT("1-0");
			return FString::Printf(TEXT("%sM%d"), Value > 0 ? TEXT("") : TEXT("-"), FMath::Abs(Value));
		}
		return FString::Printf(TEXT("%+.1f"), Value / 100.f);
	}

	/** Mark and colour of a classification (chess.com / lichess conventions). */
	void ClassStyle(const FString& Class, FString& Mark, FLinearColor& Color)
	{
		Mark.Empty();
		Color = FLinearColor(0.84f, 0.80f, 0.72f);
		if (Class == TEXT("inaccuracy")) { Mark = TEXT("?!"); Color = FLinearColor(0.95f, 0.80f, 0.32f); }
		else if (Class == TEXT("mistake")) { Mark = TEXT("?"); Color = FLinearColor(0.95f, 0.52f, 0.22f); }
		else if (Class == TEXT("blunder")) { Mark = TEXT("??"); Color = FLinearColor(0.92f, 0.22f, 0.16f); }
	}
}

void ATCHUD::SyncReviewBoard(UTCCoreClient* C, ATCBoard* B)
{
	if (!C || C->GetReviewStatus() != TEXT("ready")) return;
	const FTCReview& R = C->GetReview();
	ReviewPly = FMath::Clamp(ReviewPly, 0, R.Plies.Num());
	if (!B) return;
	if (ReviewShownPly == ReviewPly && B->IsReviewing()) return;
	FString LF, LT, BF, BT;
	if (ReviewPly > 0)
	{
		const FTCReviewPly& P = R.Plies[ReviewPly - 1];
		LF = P.Uci.Left(2); LT = P.Uci.Mid(2, 2);
		if (P.BestUci.Len() >= 4 && P.BestUci != P.Uci) { BF = P.BestUci.Left(2); BT = P.BestUci.Mid(2, 2); }
	}
	B->ShowReviewPosition(R.FenAt(ReviewPly), LF, LT, BF, BT);
	ReviewShownPly = ReviewPly;
}

void ATCHUD::DrawReview(UTCCoreClient* C, ATCBoard* B)
{
	const float U = Ui();
	const FLinearColor Ink(0.9f, 0.86f, 0.78f), Dim(0.6f, 0.56f, 0.5f);
	const FString Status = C->GetReviewStatus();
	{
		// a human opponent's rematch offer must stay answerable while we review (the end card is hidden)
		const FTCGameState& S = C->GetState();
		const FString Me = C->GetMyColor();
		if (!S.RematchOfferBy.IsEmpty())
		{
			const float Rx = Canvas->ClipX * 0.5f, Ry = 150.f * U;
			if (S.RematchOfferBy != Me)
			{
				Text(TEXT("Your opponent offers a rematch"), Rx, Ry, Ink, 0.9f, true);
				Button(TEXT("rematch"), TEXT("Accept Rematch"), Rx - 130.f * U, Ry + 32.f * U, 260.f, ETCButton::Primary);
			}
			else Text(TEXT("Rematch offered - waiting for your opponent"), Rx, Ry, Dim, 0.85f, true, ETCUiFont::SansLight);
		}
	}
	// right panel: title, accuracy, move list
	const float Pw = 380.f * U, Px = Canvas->ClipX - 30.f * U - Pw, Py = 190.f * U, Ph = Canvas->ClipY - Py - 180.f * U;
	Plate(Px, Py, Pw, Ph, 0.88f, 0.35f);  // opaque enough to read over the raised clipboard
	Text(TEXT("GAME REVIEW"), Px + 22.f * U, Py + 16.f * U, Ink, 1.15f, false, ETCUiFont::Title);
	const float Cx = Canvas->ClipX * 0.5f;
	if (Status != TEXT("ready"))
	{
		if (Status == TEXT("failed"))
		{
			Text(TEXT("No analysis"), Px + 22.f * U, Py + 64.f * U, FLinearColor(0.92f, 0.4f, 0.3f), 0.95f);
			Text(C->GetReviewError(), Px + 22.f * U, Py + 94.f * U, Dim, 0.72f, false, ETCUiFont::SansLight);
			Button(TEXT("rv_retry"), TEXT("Try Again"), Px + 22.f * U, Py + 132.f * U, 200.f, ETCButton::Boxed);
		}
		else
		{
			const int32 Done = C->GetReviewDone(), Total = FMath::Max(1, C->GetReviewTotal());
			Text(FString::Printf(TEXT("Analysing  %d / %d"), Done, Total), Px + 22.f * U, Py + 64.f * U, Ink, 0.95f);
			const float Bw = Pw - 44.f * U;
			DrawRect(FLinearColor(0.1f, 0.09f, 0.08f, 0.9f), Px + 22.f * U, Py + 100.f * U, Bw, 6.f * U);
			DrawRect(FLinearColor(0.75f, 0.62f, 0.4f, 0.95f), Px + 22.f * U, Py + 100.f * U, Bw * Done / Total, 6.f * U);
			Text(TEXT("Stockfish checks every position"), Px + 22.f * U, Py + 118.f * U, Dim, 0.72f, false, ETCUiFont::SansLight);
		}
		Button(TEXT("rv_exit"), TEXT("Exit Review"), Cx - 110.f * U, Canvas->ClipY - 92.f * U, 220.f, ETCButton::Boxed);
		return;
	}
	SyncReviewBoard(C, B);
	const FTCReview& R = C->GetReview();
	ReviewPly = FMath::Clamp(ReviewPly, 0, R.Plies.Num());  // every index below relies on it
	const auto Acc = [](float A) { return A < 0.f ? FString(TEXT("-")) : FString::Printf(TEXT("%.1f"), A); };
	Text(TEXT("ACCURACY"), Px + 22.f * U, Py + 58.f * U, Dim, 0.7f, false, ETCUiFont::Title);
	Text(FString::Printf(TEXT("White  %s"), *Acc(R.AccuracyW)), Px + 22.f * U, Py + 82.f * U, Ink, 1.0f);
	Text(FString::Printf(TEXT("Black  %s"), *Acc(R.AccuracyB)), Px + 200.f * U, Py + 82.f * U, Ink, 1.0f);
	DrawRect(FLinearColor(0.62f, 0.55f, 0.42f, 0.35f), Px + 22.f * U, Py + 122.f * U, Pw - 44.f * U, 1.f);
	// move list: one row per move number, White and Black columns, the selected ply on a lit plate
	const float RowH = 27.f * U, ListY = Py + 134.f * U, ListH = Ph - 146.f * U;
	const bool bBlackFirst = R.Plies.Num() > 0 && R.Plies[0].Color == TEXT("b");
	const auto RowOf = [&](int32 Index) { return (Index + (bBlackFirst ? 1 : 0)) / 2; };
	const int32 Rows = R.Plies.Num() ? RowOf(R.Plies.Num() - 1) + 1 : 0;
	const int32 Visible = FMath::Max(1, FMath::FloorToInt(ListH / RowH));
	const int32 SelRow = ReviewPly > 0 ? RowOf(ReviewPly - 1) : 0;
	const int32 First = FMath::Clamp(SelRow - Visible / 2, 0, FMath::Max(0, Rows - Visible));
	int32 FullMove = 1;
	{
		TArray<FString> F;
		R.StartFen.ParseIntoArray(F, TEXT(" "));
		if (F.Num() >= 6) FullMove = FMath::Max(1, FCString::Atoi(*F[5]));
	}
	for (int32 i = 0; i < R.Plies.Num(); ++i)
	{
		const int32 Row = RowOf(i);
		if (Row < First || Row >= First + Visible) continue;
		const float Y = ListY + (Row - First) * RowH;
		const bool bWhite = R.Plies[i].Color == TEXT("w");
		if (bWhite || i == 0) Text(FString::Printf(TEXT("%d."), FullMove + Row), Px + 22.f * U, Y + 2.f * U, Dim, 0.8f, false, ETCUiFont::SansLight);
		const float X = Px + (bWhite ? 80.f : 220.f) * U, W = 130.f * U;
		const bool bSel = ReviewPly == i + 1;
		if (bSel) Plate(X - 6.f * U, Y, W, RowH - 2.f * U, 0.85f, 0.7f, FLinearColor(0.17f, 0.12f, 0.065f));
		FString Mark;
		FLinearColor Col;
		ClassStyle(R.Plies[i].Classification, Mark, Col);
		Text(R.Plies[i].San + Mark, X, Y + 2.f * U, bSel ? FLinearColor(1.f, 0.94f, 0.82f) : Col, 0.85f);
		Buttons.Add({FString::Printf(TEXT("rv_ply_%d"), i + 1), R.Plies[i].San, FVector2D(X - 6.f * U, Y), FVector2D(W, RowH)});
	}
	// evaluation bar at the left edge of the board view: White's share from the bottom
	const FTCReviewPly* Cur = ReviewPly > 0 ? &R.Plies[ReviewPly - 1] : nullptr;
	const FString Fen = R.FenAt(ReviewPly);
	FString EKind = TEXT("cp");
	int32 EVal = 0;
	if (Cur) { EKind = Cur->EvalAfterKind; EVal = Cur->EvalAfter; }
	else if (R.Plies.Num()) { EKind = R.Plies[0].EvalBeforeKind; EVal = R.Plies[0].EvalBefore; }
	const float Wp = WhiteWinPercent(EKind, EVal, Fen);
	const float Bx = 60.f * U, By = 190.f * U, Bw = 26.f * U, Bh = Canvas->ClipY - By - 230.f * U;
	Plate(Bx - 3.f * U, By - 3.f * U, Bw + 6.f * U, Bh + 6.f * U, 0.7f, 0.35f);
	DrawRect(FLinearColor(0.05f, 0.045f, 0.04f, 1.f), Bx, By, Bw, Bh);
	DrawRect(FLinearColor(0.88f, 0.84f, 0.76f, 1.f), Bx, By + Bh * (1.f - Wp / 100.f), Bw, Bh * Wp / 100.f);
	DrawRect(FLinearColor(0.62f, 0.55f, 0.42f, 0.8f), Bx - 3.f * U, By + Bh * 0.5f, Bw + 6.f * U, 1.f);
	Text(EvalText(EKind, EVal, Fen), Bx + Bw * 0.5f, Wp >= 50.f ? By + Bh + 8.f * U : By - 30.f * U, Ink, 0.8f, true);
	// the selected move: what it was, how it was judged, what the engine preferred
	FString Line = TEXT("Start position");
	FLinearColor LineCol = Ink;
	if (Cur)
	{
		FString Mark;
		ClassStyle(Cur->Classification, Mark, LineCol);
		const int32 Num = FullMove + RowOf(ReviewPly - 1);
		const FString Cls = Cur->Classification.Left(1).ToUpper() + Cur->Classification.Mid(1);
		Line = FString::Printf(TEXT("%d.%s %s%s   %s"), Num, Cur->Color == TEXT("w") ? TEXT("") : TEXT(".."), *Cur->San, *Mark, *Cls);
		if (!Cur->BestSan.IsEmpty() && Cur->BestUci != Cur->Uci) Line += FString::Printf(TEXT("   -   best was %s"), *Cur->BestSan);
		if (Cur->Classification == TEXT("best") || Cur->Classification == TEXT("good")) LineCol = Ink;
	}
	Text(Line, Cx, Canvas->ClipY - 150.f * U, LineCol, 1.0f, true);
	// step buttons and the way back to the end card
	const float Sy = Canvas->ClipY - 104.f * U, Bs = 64.f;
	float Sx = Cx - (4.f * Bs * U + 3.f * 8.f * U + 16.f * U + 200.f * U) * 0.5f;
	const TCHAR* Ids[] = {TEXT("rv_first"), TEXT("rv_prev"), TEXT("rv_next"), TEXT("rv_last")};
	const TCHAR* Labels[] = {TEXT("|<"), TEXT("<"), TEXT(">"), TEXT(">|")};
	for (int32 k = 0; k < 4; ++k) { Button(Ids[k], Labels[k], Sx, Sy, Bs, ETCButton::Boxed); Sx += Bs * U + 8.f * U; }
	Button(TEXT("rv_exit"), TEXT("Exit Review"), Sx + 8.f * U, Sy, 200.f, ETCButton::Primary);
	Text(FString::Printf(TEXT("Left / Right  step    Home / End  jump    Esc  exit      %s, depth %d  (%s)"), *R.Engine, R.Depth, *R.ThresholdsVersion),
		Cx, Canvas->ClipY - 52.f * U, FLinearColor(0.5f, 0.47f, 0.43f, 0.85f), 0.62f, true, ETCUiFont::SansLight);
}
