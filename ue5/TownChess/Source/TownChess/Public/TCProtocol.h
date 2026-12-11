#pragma once

#include "CoreMinimal.h"
#include "TCProtocol.generated.h"

class FJsonObject;

/**
 * Wire types of the TownChess protocol v2 (JSON Schema in docs/protocol, docs/NETWORKING.md).
 * These are plain data mirrors of what the core sends. The client never computes chess rules from them: legal moves,
 * move effects, status and results all arrive from the core.
 */

UENUM(BlueprintType)
enum class ETCEffectKind : uint8 { Move, Capture, Promote };

USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCMoveEffect
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) ETCEffectKind Kind = ETCEffectKind::Move;
	/** 'p','n','b','r','q','k' (for Promote: the new piece). */
	UPROPERTY(BlueprintReadOnly) FString Piece;
	/** 'w' or 'b' */
	UPROPERTY(BlueprintReadOnly) FString Color;
	/** Move: origin; Capture/Promote: the square concerned. */
	UPROPERTY(BlueprintReadOnly) FString From;
	/** Move only. */
	UPROPERTY(BlueprintReadOnly) FString To;
};

USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCMoveRecord
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString From;
	UPROPERTY(BlueprintReadOnly) FString To;
	UPROPERTY(BlueprintReadOnly) FString Promotion;
	UPROPERTY(BlueprintReadOnly) FString San;
	UPROPERTY(BlueprintReadOnly) FString Color;
	UPROPERTY(BlueprintReadOnly) FString FenAfter;
	UPROPERTY(BlueprintReadOnly) TArray<FTCMoveEffect> Effects;
};

USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCPlayer
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString Id;
	UPROPERTY(BlueprintReadOnly) FString Username;
	/** -1 when the core sends null (engine seats are unrated). */
	UPROPERTY(BlueprintReadOnly) int32 Rating = -1;
	UPROPERTY(BlueprintReadOnly) FString AiLevel;
	bool IsValid() const { return !Id.IsEmpty(); }
};

USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCGameEvent
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString Type;
	UPROPERTY(BlueprintReadOnly) int32 Ply = 0;
	UPROPERTY(BlueprintReadOnly) FString Color;
	UPROPERTY(BlueprintReadOnly) FString San;
};

USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCGameState
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString Id;
	UPROPERTY(BlueprintReadOnly) FTCPlayer White;
	UPROPERTY(BlueprintReadOnly) FTCPlayer Black;
	UPROPERTY(BlueprintReadOnly) FString Fen;
	UPROPERTY(BlueprintReadOnly) TArray<FTCMoveRecord> History;
	UPROPERTY(BlueprintReadOnly) FString Turn;
	UPROPERTY(BlueprintReadOnly) double WhiteClockMs = 0;
	UPROPERTY(BlueprintReadOnly) double BlackClockMs = 0;
	UPROPERTY(BlueprintReadOnly) double InitialMs = 0;
	/** Whose clock is running ("w"/"b"), empty when none is (before both first moves, untimed, game over). */
	UPROPERTY(BlueprintReadOnly) FString ClockRunning;
	UPROPERTY(BlueprintReadOnly) FString Status;
	UPROPERTY(BlueprintReadOnly) FString Winner;
	UPROPERTY(BlueprintReadOnly) FString Termination;
	UPROPERTY(BlueprintReadOnly) bool bRated = false;
	UPROPERTY(BlueprintReadOnly) FString DrawOfferBy;
	UPROPERTY(BlueprintReadOnly) FString RematchOfferBy;
	UPROPERTY(BlueprintReadOnly) FString DrawPolicy;
	UPROPERTY(BlueprintReadOnly) FString ClaimableDraw;
	/** UCI moves for the side to move ("e2e4", "e7e8q"): the only source of move hints. */
	UPROPERTY(BlueprintReadOnly) TArray<FString> LegalMoves;
	UPROPERTY(BlueprintReadOnly) FString OpeningName;
	UPROPERTY(BlueprintReadOnly) FString OpeningEco;
	UPROPERTY(BlueprintReadOnly) TArray<FTCGameEvent> LastEvents;
	UPROPERTY(BlueprintReadOnly) int32 EventSeq = 0;
	UPROPERTY(BlueprintReadOnly) TArray<FString> Disconnected;
	/** Untimed games report initialMs 0. */
	bool IsTimed() const { return InitialMs > 0; }
	bool IsActive() const { return Status == TEXT("active"); }
	bool IsFinished() const { return !Status.IsEmpty() && Status != TEXT("active") && Status != TEXT("waiting"); }
	/** Board placement from the FEN: square -> "wp", "bk", ... */
	TMap<FString, FString> PiecesFromFen() const;
};

/** One ply of a post-game review (REVIEW_RESULT.review.plies[]); evaluations are from White's point of view. */
USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCReviewPly
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) int32 Ply = 0;
	UPROPERTY(BlueprintReadOnly) FString Color;
	UPROPERTY(BlueprintReadOnly) FString San;
	UPROPERTY(BlueprintReadOnly) FString Uci;
	UPROPERTY(BlueprintReadOnly) FString FenAfter;
	/** "cp" or "mate"; value in centipawns or moves to mate (mate 0: the side to move in that position is mated). */
	UPROPERTY(BlueprintReadOnly) FString EvalBeforeKind;
	UPROPERTY(BlueprintReadOnly) int32 EvalBefore = 0;
	UPROPERTY(BlueprintReadOnly) FString EvalAfterKind;
	UPROPERTY(BlueprintReadOnly) int32 EvalAfter = 0;
	/** The engine's best move in the position before this ply (empty when none). */
	UPROPERTY(BlueprintReadOnly) FString BestUci;
	UPROPERTY(BlueprintReadOnly) FString BestSan;
	/** best, good, inaccuracy, mistake, blunder (provisional thresholds, see ThresholdsVersion). */
	UPROPERTY(BlueprintReadOnly) FString Classification;
};

/** A finished game's review as computed by the core (docs/NETWORKING.md "Post-game review"). */
USTRUCT(BlueprintType)
struct TOWNCHESS_API FTCReview
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadOnly) FString GameId;
	UPROPERTY(BlueprintReadOnly) FString Engine;
	UPROPERTY(BlueprintReadOnly) FString StartFen;
	/** Accuracy 0..100, -1 when the side made no move. */
	UPROPERTY(BlueprintReadOnly) float AccuracyW = -1.f;
	UPROPERTY(BlueprintReadOnly) float AccuracyB = -1.f;
	UPROPERTY(BlueprintReadOnly) FString ThresholdsVersion;
	UPROPERTY(BlueprintReadOnly) int32 Depth = 0;
	UPROPERTY(BlueprintReadOnly) TArray<FTCReviewPly> Plies;
	/** FEN shown at review ply `Ply` (0 = start position). */
	FString FenAt(int32 Ply) const { return Ply <= 0 || Plies.IsEmpty() ? StartFen : Plies[FMath::Min(Ply, Plies.Num()) - 1].FenAfter; }
};

/** Board placement of any FEN: square -> "wp", "bk", ... */
TOWNCHESS_API TMap<FString, FString> TCPiecesFromFen(const FString& Fen);

namespace TCProtocol
{
	/** REVIEW_RESULT message -> FTCReview. */
	TOWNCHESS_API bool ParseReview(const TSharedPtr<FJsonObject>& Msg, FTCReview& Out);
	TOWNCHESS_API bool ParseState(const TSharedPtr<FJsonObject>& Obj, FTCGameState& Out);
	TOWNCHESS_API FString ToJson(const TSharedRef<FJsonObject>& Obj);
	TOWNCHESS_API TSharedPtr<FJsonObject> FromJson(const FString& Text);
	/** "e2" -> (4,1); false if malformed. */
	TOWNCHESS_API bool SquareToFileRank(const FString& Square, int32& File, int32& Rank);
	TOWNCHESS_API FString FileRankToSquare(int32 File, int32 Rank);
}
