param([string]$Port = 'COM3', [ValidateSet('WiFi','WiFiOn','WiFiOff','ForgetWiFi','Test','Live')][string]$Mode = 'Live')
# USB CDC must be enabled in Arduino Tools; close Serial Monitor first.
$ErrorActionPreference = 'Stop'
function Get-Crc([string]$Text) {
    [int]$crc = 65535
    foreach ($b in [Text.Encoding]::ASCII.GetBytes($Text)) {
        $crc = $crc -bxor ([int]$b -shl 8)
        for ($i=0;$i -lt 8;$i++) {
            if ($crc -band 32768) { $crc = (($crc -shl 1) -bxor 4129) -band 65535 }
            else { $crc = ($crc -shl 1) -band 65535 }
        }
    }
    return ('{0:X4}' -f $crc)
}
$serial = New-Object System.IO.Ports.SerialPort($Port,115200,'None',8,'One')
$serial.NewLine = "`n"
$serial.Encoding = [Text.UTF8Encoding]::new($false)
$serial.DtrEnable = $false
$serial.RtsEnable = $false
$serial.WriteTimeout = 1000
try {
    $serial.Open()
    Start-Sleep -Milliseconds 700
    if ($Mode -eq 'WiFi') {
        Write-Host 'Wi-Fi credentials will be saved locally in ESP32 NVS (not encrypted). Use ForgetWiFi to remove the saved network.'
        if ((Read-Host 'Save network on the ESP32? Type YES') -cne 'YES') { return }
        $ssid = Read-Host 'Wi-Fi SSID'
        $secret = Read-Host 'Wi-Fi password (local only)' -AsSecureString
        $ptr = [Runtime.InteropServices.Marshal]::SecureStringToBSTR($secret)
        try { $pass = [Runtime.InteropServices.Marshal]::PtrToStringBSTR($ptr); if ($ssid.Contains('|') -or $ssid.Contains("`n") -or $ssid.Contains("`r") -or [Text.Encoding]::UTF8.GetByteCount($ssid) -notin (1..32)) {throw 'Invalid SSID'}; if ($pass.Contains("`n") -or $pass.Contains("`r") -or [Text.Encoding]::UTF8.GetByteCount($pass) -gt 64) {throw 'Invalid password length or character'}; $serial.WriteLine('WIFI ' + $ssid + '|' + $pass) }
        finally { [Runtime.InteropServices.Marshal]::ZeroFreeBSTR($ptr); $pass=$null }
    } elseif ($Mode -eq 'WiFiOn') { $serial.WriteLine('WIFI ON')
    } elseif ($Mode -eq 'WiFiOff') { $serial.WriteLine('WIFI OFF')
    } elseif ($Mode -eq 'ForgetWiFi') { $serial.WriteLine('WIFI FORGET')
    } elseif ($Mode -eq 'Test') {
        $serial.WriteLine('USB')
        Write-Host 'Sending simulated packets over USB. Ctrl+C stops; display must show stale after 1s.'
        for ($seq=1; ; $seq++) {
            $v = 60 + ($seq % 40)
            $body = "H1,$seq,255,$v,$($v+1),$($v+2),$($v+3),320,321,322,323,$($seq*10),$($seq*10+1),$($seq*10+2),$($seq*10+3),1500,1510,1500,1500,2057,3226,24200,23100"
            $serial.WriteLine($body + '*' + (Get-Crc $body))
            Start-Sleep -Milliseconds 100
        }
    } elseif ($Mode -eq 'Live') { $serial.WriteLine($Mode.ToUpperInvariant()) }
    Write-Host 'Command sent; confirm result on LCD (no acknowledgement protocol).'
} finally { if($serial.IsOpen){$serial.Close()};$serial.Dispose() }
