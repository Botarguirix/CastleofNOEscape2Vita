# Pasa los manuales PDF de tu copia del juego a PNG para la opcion MANUAL de la Vita.
# Usa el lector de PDF de Windows 10/11 (no instala nada). Uso, con Windows PowerShell 5.1:
#   powershell -ExecutionPolicy Bypass -File tools\manual.ps1 -Juego "<carpeta del juego>" -Salida "<carpeta manual>"
# Resultado: <Salida>\<IDIOMA>\01.png ... (una pagina del librito por imagen); copiar a ux0:data/cone2/manual
param([Parameter(Mandatory)][string]$Juego, [Parameter(Mandatory)][string]$Salida, [int]$Ancho = 960)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Runtime.WindowsRuntime, System.Drawing
$null = [Windows.Storage.StorageFile, Windows.Storage, ContentType = WindowsRuntime]
$null = [Windows.Data.Pdf.PdfDocument, Windows.Data.Pdf, ContentType = WindowsRuntime]
$null = [Windows.Storage.Streams.InMemoryRandomAccessStream, Windows.Storage.Streams, ContentType = WindowsRuntime]
$met = [System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object { $_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 }
$conRes = $met | Where-Object { $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1' } | Select-Object -First 1
$sinRes = $met | Where-Object { $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncAction' } | Select-Object -First 1
function Wait-Res($op, $tipo) { $t = $conRes.MakeGenericMethod($tipo).Invoke($null, @($op)); $t.Wait(); $t.Result }
foreach ($pdf in Get-ChildItem (Join-Path $Juego 'Manual') -Filter 'Manual_2_*.pdf') {
    $idioma = $pdf.BaseName.Substring(9).ToUpper()
    $dir = Join-Path $Salida $idioma; $null = New-Item -ItemType Directory -Force $dir
    $arch = Wait-Res ([Windows.Storage.StorageFile]::GetFileFromPathAsync($pdf.FullName)) ([Windows.Storage.StorageFile])
    $doc = Wait-Res ([Windows.Data.Pdf.PdfDocument]::LoadFromFileAsync($arch)) ([Windows.Data.Pdf.PdfDocument])
    $n = 0
    for ($i = 0; $i -lt $doc.PageCount; $i++) {
        $pag = $doc.GetPage($i); $partes = if ($pag.Size.Width -gt 1.8 * $pag.Size.Height) { 2 } else { 1 }   # doble pagina escaneada
        $op = New-Object Windows.Data.Pdf.PdfPageRenderOptions; $op.DestinationWidth = $Ancho * $partes
        $mem = New-Object Windows.Storage.Streams.InMemoryRandomAccessStream
        $sinRes.Invoke($null, @($pag.RenderToStreamAsync($mem, $op))).Wait()
        $img = New-Object System.Drawing.Bitmap ([System.IO.WindowsRuntimeStreamExtensions]::AsStream($mem))
        # la portada escaneada es: contraportada a la izquierda, portada a la derecha. Primero la portada; la contraportada, al final
        $orden = if ($partes -eq 1) { @(0) } elseif ($i -eq 0) { @(1) } else { @(0, 1) }
        foreach ($p in $orden) {
            $w = [int]($img.Width / $partes); $n++
            $r = New-Object System.Drawing.Rectangle ($p * $w), 0, $w, $img.Height
            $c = $img.Clone($r, [System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
            $c.Save((Join-Path $dir ('{0:00}.png' -f $n)), [System.Drawing.Imaging.ImageFormat]::Png); $c.Dispose()
        }
        $img.Dispose(); $mem.Dispose(); $pag.Dispose()
    }
    "$idioma`: $n paginas"
}
