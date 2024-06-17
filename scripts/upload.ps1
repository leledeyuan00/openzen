# Upload the release to Bitbucket
cd ..
$filePath = (Get-ChildItem -Path . -Filter "OpenZen-*.zip").FullName
echo "Uploading the release `"$filePath`" to Bitbucket ..."
echo "Using BITBUCKET_ACCESS_TOKEN[0:6]: $($env:BITBUCKET_ACCESS_TOKEN.Substring(0, 6))"

$uri = "https://api.bitbucket.org/2.0/repositories/lpresearch/openzen/downloads"
$headers = @{
    "Authorization" = "Bearer $env:BITBUCKET_ACCESS_TOKEN"
}
$fileBytes = [System.IO.File]::ReadAllBytes($filePath);
$fileEnc = [System.Text.Encoding]::GetEncoding("ISO-8859-1").GetString($fileBytes);
$boundary = [System.Guid]::NewGuid().ToString(); 
$LF = "`r`n";

$bodyLines = ( 
    "--$boundary",
    "Content-Disposition: form-data; name=`"files`"; filename=`"$filePath`"",
    "Content-Type: application/octet-stream$LF",
    $fileEnc,
    "--$boundary--$LF" 
) -join $LF

Invoke-RestMethod -Uri $uri -Method Post -ContentType "multipart/form-data; boundary=`"$boundary`"" -Body $bodyLines -Headers $headers

cd scripts