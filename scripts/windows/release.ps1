# This script is called from root directory of the project

# Define the Python version from the script argument
$pythonVersion = $args[0]

# Check if the $pythonVersion starts with "py"
if ($pythonVersion -notlike "py*") {
    Write-Host "Invalid python version. Please use the format 'py<version>'"
    exit 1
}

# Define the virtual environment directory (you need to set this to your actual venv directory path)
# Check if the variable is not set or null
if ($env:pythonVenvDir -eq $null) {
    Write-Host "Variable 'pythonVenvDir' is not set."
    exit 1
}

# Construct the path to the activation script
$activateScript = "$env:pythonVenvDir\$pythonVersion\Scripts\Activate.ps1"

# Check if the activation script exists
if (-Not (Test-Path $activateScript)) {
    Write-Host "Activation script not found: $activateScript"
    exit 1
}

# Activate the virtual environment
Write-Host "Activating virtual environment: $pythonVersion"
& $activateScript

# Build the setup.py
Write-Host "Building setup.py:"
Copy-Item -Path "scripts/python/setup.py" -Destination "build/"
python build/setup.py --sources=src/bindings/OpenZenPython.cpp --include_dirs=include --library_dirs=build/Release --output_dir=build

Write-Host "$pyhonVersion library built successfully."