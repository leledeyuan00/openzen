# Define the Python version from the script argument
$pythonVersion = $args[0]

# Check if the $pythonVersion starts with "py"
if ($pythonVersion -notlike "py*") {
    Write-Host "Invalid python version. Please use the format 'py<version>'"
    exit 1
}

# Define the virtual environment directory (you need to set this to your actual venv directory path)
# Check if the variable is not set or null
if ($pythonVenvDir -eq $null) {
    Write-Host "Variable 'pythonVenvDir' is not set."
    exit 1
}

# Construct the path to the activation script
$activateScript = "$pythonVenvDir\$pythonVersion\Scripts\Activate.ps1"

# Check if the activation script exists
if (-Not (Test-Path $activateScript)) {
    Write-Host "Activation script not found: $activateScript"
    exit 1
}

# Activate the virtual environment
Write-Host "Activating virtual environment: $pythonVersion"
& $activateScript

# Create an output folder
# Check if the directory exists
$outputDirName = "lib-$pythonVersion"
if (Test-Path $outputDirName) {
    # If it exists, remove it
    Remove-Item -Path $outputDirName -Recurse -Force
}
New-Item -Name $outputDirName -ItemType Directory

# Build the setup.py
Write-Host "Building setup.py:"
python setup.py build_ext --build-lib $outputDirName

# Change to the newly created directory
Set-Location -Path $outputDirName

# Copy the DLL files
Copy-Item -Path "..\..\build\Debug\OpenZen.dll" -Destination $outputDirName -Force
Copy-Item -Path "..\..\build\SiUSBXp.dll" -Destination $outputDirName -Force

Write-Host "$pyhonVersion library built successfully."