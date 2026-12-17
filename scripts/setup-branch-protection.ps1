# Branch Protection Setup Script
# CTO/CEO - Configure branch protection for main branch

param(
    [string]$Repository = "wow-client/wow-3.3.5a-client",
    [string]$MainBranch = "main",
    [string]$Token = $env:GITHUB_TOKEN
)

# Verificar se o token está disponível
if (-not $Token) {
    Write-Host "ERROR: GITHUB_TOKEN não encontrado"
    Write-Host "Configure o token manualmente ou use: https://github.com/$Repository/settings/branches"
    exit 1
}

$headers = @{
    "Authorization" = "token $Token"
    "Accept" = "application/vnd.github.v3+json"
}

$body = @{
    required_status_checks = @{
        strict = $true
        contexts = @(
            "Build (x64 Release)",
            "SonarQube Analysis",
            "Security Scan"
        )
    }
    enforce_admins = $true
    required_pull_request_reviews = @{
        dismiss_stale_reviews = $true
        require_code_owner_reviews = $false
    }
    restrictions = $null
    allow_force_pushes = $false
    allow_deletions = $false
} | ConvertTo-Json -Depth 10

try {
    $uri = "https://api.github.com/repos/$Repository/branches/$MainBranch/protection"
    
    # Primeiro, deletar regra existente se houver
    try {
        Invoke-RestMethod -Uri $uri -Method DELETE -Headers $headers -ErrorAction SilentlyContinue
    } catch {}
    
    # Criar nova regra
    Invoke-RestMethod -Uri $uri -Method PUT -Headers $headers -Body $body
    
    Write-Host "SUCCESS: Branch protection configurada para '$MainBranch'"
    Write-Host "Status checks obrigatórios: Build (x64 Release), SonarQube Analysis, Security Scan"
    Write-Host "Admin enforcement: Ativado"
    Write-Host "PR reviews: Obrigatório"
}
catch {
    Write-Host "ERROR: Falha ao configurar branch protection"
    Write-Host $_.Exception.Message
    
    # Instruções para configuração manual
    Write-Host "`n=== INSTRUÇÕES PARA CONFIGURAÇÃO MANUAL ==="
    Write-Host "1. Acesse: https://github.com/$Repository/settings/branches"
    Write-Host "2. Em 'Branch protection rules' clique em 'Add rule'"
    Write-Host "3. Configure:"
    Write-Host "   - Branch name pattern: main"
    Write-Host "   - Require pull request: ✓"
    Write-Host "   - Require status checks: ✓"
    Write-Host "   - Status checks: Build (x64 Release), SonarQube Analysis, Security Scan"
    Write-Host "   - Include administrators: ✓"</nolês
}