<#
.SYNOPSIS
    Configura e compila o cliente WoW 3.3.5a (x64 ou Win32).

.DESCRIPTION
    Script unico de build do repositorio. Usa o gerador "Visual Studio 17 2022"
    (VS 2022 / Build Tools com workload C++).

    x64 e o alvo principal. Win32 serve para conferir layouts de struct contra o
    binario original de 32 bits e exige NASM + DivxDecoder.dll do cliente 3.3.5a.

.PARAMETER Arch
    x64 (padrao) ou Win32.

.PARAMETER Config
    Release (padrao), Debug, RelWithDebInfo ou MinSizeRel.

.PARAMETER Target
    Alvo do CMake (padrao WowClient). Use Wow para o cliente sem crash logger.

.PARAMETER Clean
    Remove o diretorio de build da arquitetura antes de configurar.

.PARAMETER ConfigureOnly
    Apenas roda o CMake configure, sem compilar.

.PARAMETER Test
    Configura com ENABLE_TESTS=ON, compila tudo e roda o ctest no fim.

.PARAMETER CMakePath
    Caminho explicito para cmake.exe (senao procura no PATH e nos locais comuns).

.EXAMPLE
    .\build.ps1

.EXAMPLE
    .\build.ps1 -Arch Win32 -Target Wow

.EXAMPLE
    .\build.ps1 -Clean -ConfigureOnly
#>
[CmdletBinding()]
param(
    [ValidateSet('x64', 'Win32')]
    [string]$Arch = 'x64',

    [ValidateSet('Debug', 'Release', 'RelWithDebInfo', 'MinSizeRel')]
    [string]$Config = 'Release',

    [string]$Target = 'WowClient',

    [switch]$Clean,

    [switch]$ConfigureOnly,

    [switch]$Test,

    [string]$CMakePath
)

$ErrorActionPreference = 'Stop'

$root = $PSScriptRoot
$sourceDir = Join-Path $root 'client'
$buildDir = Join-Path $root (Join-Path 'build' $Arch)

function Find-CMake {
    if ($CMakePath) {
        if (-not (Test-Path $CMakePath)) {
            throw "cmake.exe nao encontrado em: $CMakePath"
        }

        return (Resolve-Path $CMakePath).Path
    }

    $cmd = Get-Command cmake -ErrorAction SilentlyContinue

    if ($cmd) {
        return $cmd.Source
    }

    $candidates = @(
        "$env:LOCALAPPDATA\Microsoft\WinGet\Packages\Kitware.CMake_Microsoft.Winget.Source_8wekyb3d8bbwe\cmake-*\bin\cmake.exe",
        "$env:ProgramFiles\CMake\bin\cmake.exe",
        "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe",
        "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
    )

    foreach ($candidate in $candidates) {
        $hit = Get-ChildItem $candidate -ErrorAction SilentlyContinue | Select-Object -First 1

        if ($hit) {
            return $hit.FullName
        }
    }

    throw 'cmake.exe nao encontrado. Instale o CMake ou passe -CMakePath.'
}

function Find-Nasm {
    $cmd = Get-Command nasm -ErrorAction SilentlyContinue

    if ($cmd) {
        return $cmd.Source
    }

    $candidates = @(
        "$env:LOCALAPPDATA\nasm\nasm-*\nasm.exe",
        "$env:ProgramFiles\NASM\nasm.exe"
    )

    foreach ($candidate in $candidates) {
        $hit = Get-ChildItem $candidate -ErrorAction SilentlyContinue | Select-Object -First 1

        if ($hit) {
            return $hit.FullName
        }
    }

    return $null
}

$cmake = Find-CMake

if ($Clean -and (Test-Path $buildDir)) {
    Write-Host "Removendo $buildDir"
    Remove-Item $buildDir -Recurse -Force
}

$configureArgs = @(
    '-S', $sourceDir,
    '-B', $buildDir,
    '-G', 'Visual Studio 17 2022',
    '-A', $Arch
)

if ($Test) {
    $configureArgs += '-DENABLE_TESTS=ON'
}

if ($Arch -eq 'Win32') {
    $nasm = Find-Nasm

    if ($nasm) {
        $configureArgs += "-DNASM_EXECUTABLE=$nasm"
    } else {
        Write-Warning 'NASM nao encontrado: o build Win32 do SoundEngine vai falhar. Instale ou coloque nasm.exe no PATH.'
    }

    $divx = Join-Path $sourceDir 'ThirdParty\DivxDecoder\DivxDecoder.dll'

    if (-not (Test-Path $divx)) {
        Write-Warning "DivxDecoder.dll ausente em $divx; copie do cliente 3.3.5a para linkar o Win32."
    }
}

Write-Host "cmake: $cmake"
Write-Host "fonte: $sourceDir"
Write-Host "build: $buildDir ($Arch, $Config, alvo $Target)"

& $cmake @configureArgs

if ($LASTEXITCODE -ne 0) {
    throw "CMake configure falhou (exit $LASTEXITCODE)."
}

if (-not $ConfigureOnly) {
    & $cmake --build $buildDir --config $Config --target $Target --parallel

    if ($LASTEXITCODE -ne 0) {
        throw "Build falhou (exit $LASTEXITCODE)."
    }

    if ($Test) {
        & $cmake --build $buildDir --config $Config --parallel

        if ($LASTEXITCODE -ne 0) {
            throw "Build dos testes falhou (exit $LASTEXITCODE)."
        }

        $ctest = Join-Path (Split-Path $cmake -Parent) 'ctest.exe'

        if (-not (Test-Path $ctest)) {
            $ctest = 'ctest'
        }

        & $ctest --test-dir $buildDir -C $Config --output-on-failure

        if ($LASTEXITCODE -ne 0) {
            throw "Testes falharam (exit $LASTEXITCODE)."
        }
    }

    $outDir = Join-Path $sourceDir 'bin\Win'
    Write-Host "OK - saida em $outDir"
}
