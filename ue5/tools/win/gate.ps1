# Release gate for a beta candidate (docs/BETA.md G2, S1, S2, S3, S4), the same steps as the 2026-10-14..16 gates:
#   gate.ps1 [-Games 10] [-SkipPackage]
# Takes the build-PC lock, pulls, rebuilds the level and the editor, packages, then runs test_package, the UE autotest
# suite, the kill/reconnect test and beta_checks (N packaged games + the 2560x1440 perf game). Every step's outcome is
# printed and written to C:\TownChess\logs\gate-<date>.txt; a step that did not run says so (never a silent pass).
param([int]$Games = 10, [switch]$SkipPackage)
$ErrorActionPreference = 'Continue'
$w = $PSScriptRoot
$log = "C:\TownChess\logs\gate-$(Get-Date -Format yyyy-MM-dd).txt"
function Step($name, [scriptblock]$body) {
  $t0 = Get-Date
  "== $name" | Tee-Object -FilePath $log -Append
  try { & $body 2>&1 | ForEach-Object { "$_" } | Tee-Object -FilePath $log -Append }
  catch { "STEP FAILED: $name : $_" | Tee-Object -FilePath $log -Append }
  "-- $name took $([int]((Get-Date) - $t0).TotalSeconds) s" | Tee-Object -FilePath $log -Append
}
& powershell -NoProfile -ExecutionPolicy Bypass -File "$w\lock.ps1" -Action acquire -Owner gate -WaitMin 60 | Tee-Object -FilePath $log -Append
try {
  Set-Location C:\TownChess\townchess
  Step 'pull' { git pull -q --ff-only; git log -1 --format='%h %s' }
  Step 'content' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\setup_content.ps1" | Select-Object -Last 1; "CONTENT exit $LASTEXITCODE" }
  Step 'build' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\build.ps1" | Select-String 'Result:|error' ; "BUILD exit $LASTEXITCODE" }
  if ($SkipPackage) { "== package: NOT RUN (-SkipPackage)" | Tee-Object -FilePath $log -Append }
  else { Step 'package' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\package.ps1" | Select-Object -Last 4; "PACKAGE exit $LASTEXITCODE" } }
  Step 'test_package' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\test_package.ps1" }
  # per-test extras as in evidence.ps1: promo needs a start position with a pawn on e7 (without it the test plays from
  # the initial position and fails 5/8: found in the first gate run, 2026-12-09)
  $extra = @{ promo = '-tcstartfen=8/4P3/8/8/8/8/k7/4K3_w_-_-_0_1 -tcallowstartfen' }
  foreach ($test in 'cpu', 'drag', 'keys', 'rematch', 'promo', 'review') {
    # -Extra only when set: an empty string through powershell -File arrives as a missing argument and the test never
    # ran (second gate, 2026-12-09). A test that prints no RESULT line is reported NOT RUN, never passed over.
    $targs = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', "$w\autotest.ps1", '-Test', $test)
    if ($extra.ContainsKey($test)) { $targs += @('-Extra', $extra[$test]) }
    Step "autotest $test" {
      $o = @(& powershell @targs 2>&1 | ForEach-Object { "$_" })
      $o | Select-Object -Last 3
      if (-not ($o -match 'RESULT (PASS|FAIL)')) { "NOT RUN: autotest $test printed no RESULT line" }
    }
  }
  Step 'reconnect' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\reconnect.ps1" }
  Step 'beta_checks' { & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\beta_checks.ps1" -Games $Games | Select-String '"s2"|"pass"|avg|low|leftover|perf' }
}
finally {
  & powershell -NoProfile -ExecutionPolicy Bypass -File "$w\lock.ps1" -Action release -Owner gate | Tee-Object -FilePath $log -Append
}
"gate log: $log"
