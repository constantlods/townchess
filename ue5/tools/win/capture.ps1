# Reference-comparison screenshot of the uncooked game from the player's seat (Scripts/capture.py).
#   capture.ps1 -Name baseline [-Res 1920x1080] [-Preset cinematic] [-Auto cpu:novice:w:untimed]
param([string]$Name = 'shot', [string]$Res = '1920x1080', [string]$Preset = 'cinematic',
      [string]$Auto = 'cpu:novice:w:untimed', [int]$WarmSec = 30, [string]$Source = 'final', [string]$Probe = '', [string]$Extra = '')
. "$PSScriptRoot\common.ps1"
$shots = Join-Path $Workspace 'shots'
New-Item -ItemType Directory -Force $shots | Out-Null
$out = (Join-Path $shots "$Name.png").Replace('\', '/')
Remove-Item $out -ErrorAction SilentlyContinue  # the exporter overwrites without truncating: stale bytes after IEND bloat the PNGs
$script = (Join-Path $Repo 'ue5\TownChess\Scripts\capture.py').Replace('\', '/')
$log = Join-Path $Logs "capture-$Name.log"
$argv = @("`"$Project`"", '/Game/TownChess/L_Table', '-game', '-RenderOffscreen', '-nosound', '-unattended',
          "-tcauto=$Auto", "-ExecCmds=`"py $script`"", "-TCShot=$out", "-TCShotRes=$Res", "-TCPreset=$Preset",
          "-TCWarmSec=$WarmSec", "-TCSource=$Source", "-TCProbe=$Probe", "-abslog=`"$log`"") + ($Extra -split ' ' | Where-Object { $_ })
# reference shots start from a fresh game: an unfinished game in the local core's journal would be restored instead
Remove-Item (Join-Path $Repo 'ue5\TownChess\Saved\TownChess\core\journal') -Recurse -Force -ErrorAction SilentlyContinue
$p = Start-Process "$UERoot\Engine\Binaries\Win64\UnrealEditor.exe" -ArgumentList $argv -PassThru
if (-not $p.WaitForExit(900000)) { $p.Kill(); throw 'capture timed out' }
Select-String -Path $log -Pattern '\[TCSHOT\]' | ForEach-Object { $_.Line }
if (-not (Test-Path $out)) { throw "no screenshot at $out" }
# Game-path captures (-TCGamePath=1, main_view_family) write the scene's alpha (~0) into the RGBA8 target: the colour is
# right but viewers and scripts that honour alpha show a black frame (judge run 9 found it; every game-path shot since
# October was affected). Force every exported PNG opaque.
Add-Type -AssemblyName System.Drawing
$ms = New-Object System.IO.MemoryStream(, [System.IO.File]::ReadAllBytes($out))   # no file lock, no re-draw (a redraw premultiplies alpha 0 to black)
$bmp = New-Object System.Drawing.Bitmap($ms)
$rect = New-Object System.Drawing.Rectangle(0, 0, $bmp.Width, $bmp.Height)
$data = $bmp.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::ReadWrite, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
$bytes = New-Object byte[] ($data.Stride * $bmp.Height)
[System.Runtime.InteropServices.Marshal]::Copy($data.Scan0, $bytes, 0, $bytes.Length)
for ($i = 3; $i -lt $bytes.Length; $i += 4) { $bytes[$i] = 255 }
[System.Runtime.InteropServices.Marshal]::Copy($bytes, 0, $data.Scan0, $bytes.Length)
$bmp.UnlockBits($data)
$bmp.Save($out, [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose(); $ms.Dispose()
