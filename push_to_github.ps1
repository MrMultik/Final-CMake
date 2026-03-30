param(
    [string]$remoteUrl = 'https://github.com/MrMultik/Final-CMake.git',
    [string]$branch = 'main',
    [string]$commitMsg = 'Add search_engine1 project'
)

function Fail($msg) { Write-Error $msg; exit 1 }

# Check git
if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    Fail 'Git is not installed or not in PATH.'
}

# Ensure running from repository root
$repoRoot = Get-Location
Write-Host "Repository root: $repoRoot"

if (-not (Test-Path .git)) {
    Write-Host 'Initializing new git repository...'
    git init || Fail 'git init failed.'
}

# Add files
Write-Host 'Adding files...'
git add . || Fail 'git add failed.'

# Commit (only if there are staged changes)
$changes = git diff --cached --name-only
if ($changes) {
    Write-Host 'Committing...'
    git commit -m "$commitMsg" || Fail 'git commit failed.'
} else {
    Write-Host 'No changes to commit.'
}

# Configure remote
$existing = (git remote) -split "\r?\n" | Where-Object { $_ -ne '' }
if ($existing -contains 'origin') {
    Write-Host 'Setting origin URL...'
    git remote set-url origin $remoteUrl || Fail 'git remote set-url failed.'
} else {
    Write-Host 'Adding origin remote...'
    git remote add origin $remoteUrl || Fail 'git remote add failed.'
}

# Create/switch to branch and push
Write-Host "Switching to branch $branch..."
git branch -M $branch || Fail 'git branch -M failed.'

Write-Host "Pushing to $remoteUrl ($branch)..."
Write-Host 'Note: you may be prompted for credentials (use your GitHub username and a Personal Access Token instead of password).'

git push -u origin $branch || Fail 'git push failed. Check your credentials and remote permissions.'

Write-Host 'Done.'
