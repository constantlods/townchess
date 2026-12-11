# Runs Scripts/autotest.py in the uncooked game.  autotest.ps1 -Test rematch [-Auto cpu:novice:w:untimed] [-Extra '...']
param([string]$Test = 'cpu', [string]$Auto = 'cpu:novice:w:untimed', [string]$Extra = '', [int]$TimeoutSec = 900, [switch]$KeepJournal, [string]$OutName = '')
. "$PSScriptRoot\common.ps1"
$out = Join-Path $Workspace "autotest\$(if ($OutName) { $OutName } else { $Test })"  # -OutName keeps runs of one scenario apart
New-Item -ItemType Directory -Force $out | Out-Null
$script = (Join-Path $Repo 'ue5\TownChess\Scripts\autotest.py').Replace('\', '/')
$log = Join-Path $Logs "autotest-$Test.log"
$argv = @("`"$Project`"", '/Game/TownChess/L_Table', '-game', '-RenderOffscreen', '-nosound', '-unattended', "-tcauto=$Auto",
          "-ExecCmds=`"py $script`"", "-TCTest=$Test", "-TCOut=$($out.Replace('\', '/'))", "-abslog=`"$log`"") + ($Extra -split ' ' | Where-Object { $_ })
# fresh game unless -KeepJournal (the reconnect test relaunches into the saved one)
if (-not $KeepJournal) { Remove-Item (Join-Path $Repo 'ue5\TownChess\Saved\TownChess\core\journal') -Recurse -Force -ErrorAction SilentlyContinue }
# never read a previous run's result as this run's
Remove-Item (Join-Path $out 'result.json') -ErrorAction SilentlyContinue
# the review test needs a UCI engine; the dev core (tsx from the repo) has no engines/ dir, so point it at the staged one
if ($Test -eq 'review' -and -not $env:TC_STOCKFISH) {
  $sf = Join-Path $Repo 'ue5\TownChess\Content\TownChessCore\engines\stockfish.exe'
  if (Test-Path $sf) { $env:TC_STOCKFISH = $sf } else { Write-Warning "no Stockfish at ${sf}; the review test will fail with engine_unavailable" }
}
$p = Start-Process "$UERoot\Engine\Binaries\Win64\UnrealEditor.exe" -ArgumentList $argv -PassThru
if (-not $p.WaitForExit($TimeoutSec * 1000)) { $p.Kill(); throw 'autotest timed out' }
Select-String -Path $log -Pattern '\[TCTEST\] (PASS|FAIL|RESULT)' | ForEach-Object { $_.Line -replace '^.*\[TCTEST\] ', '' }
