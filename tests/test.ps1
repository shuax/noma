# Windows regression suite. Child processes run without external tools on PATH.
$ErrorActionPreference = 'Stop'
$script:checks = 0
$utf8 = [Text.UTF8Encoding]::new($false)
$root = Split-Path -Parent $PSScriptRoot

function Assert-Noma([bool]$Condition, [string]$What) {
    if (!$Condition) { throw $What }
    $script:checks++
}

function Invoke-NomaTest([string]$File, [string]$Arguments, [string]$Reject = '') {
    $info = [Diagnostics.ProcessStartInfo]::new((Join-Path $root $File), $Arguments)
    $info.WorkingDirectory = $root
    $info.UseShellExecute = $false
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.StandardOutputEncoding = $utf8
    $info.StandardErrorEncoding = $utf8
    $info.EnvironmentVariables['PATH'] = ''
    $p = [Diagnostics.Process]::Start($info)
    $stdout = $p.StandardOutput.ReadToEnd()
    $stderr = $p.StandardError.ReadToEnd()
    $p.WaitForExit()
    $status = $p.ExitCode
    $p.Dispose()
    if ($Reject) {
        Assert-Noma ($status -eq 1 -and $stderr.Contains($Reject)) "Expected '$Reject' for $Arguments, got $status $stderr"
    } else {
        Assert-Noma ($status -eq 0 -and !$stderr) "$File $Arguments exited with $status $stderr"
    }
    return $stdout
}

Push-Location $root
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    $hello = "你好，我不是人类`n"
    $exe = 'noma.exe'
    Assert-Noma ((Invoke-NomaTest $exe 'run examples/hello.noma') -ceq $hello) 'Incorrect UTF-8 output'
    Assert-Noma ((Invoke-NomaTest $exe 'run tests/core.noma') -ceq "ok`n") 'Core language tests failed'
    $help = Invoke-NomaTest $exe '--help'
    Assert-Noma ($help -notmatch '\bseal\b') 'Unexpected command in help'
    Invoke-NomaTest $exe 'seal examples/hello.noma build/forbidden.noma' 'unknown command' | Out-Null
    $visible = Invoke-NomaTest $exe 'show examples/hello.noma'
    Assert-Noma ($visible -ceq ('print("你好，我不是人类")' + "`n")) 'Unexpected visible source'
    Invoke-NomaTest $exe 'check src/compiler.noma' | Out-Null
    Invoke-NomaTest $exe 'run src/compiler.noma run examples/hello.noma' | Out-Null
    $targets = [ordered]@{ x64 = '.exe'; '386' = '.exe'; arm = ''; wasm = '.wasm' }
    foreach ($t in $targets.Keys) {
        $name = $t + $targets[$t]
        $demo = "build/hello-$name"
        $compiler = "build/noma-$name"
        Invoke-NomaTest $exe "build examples/hello.noma $t $demo" | Out-Null
        Invoke-NomaTest $exe "build src/compiler.noma $t $compiler" | Out-Null
        foreach ($path in $demo, $compiler) {
            $n = (Get-Item $path).Length
            Assert-Noma ($n -gt 0 -and $n -lt 1000000) "Unexpected size $path ($n)"
            Write-Output "$path  $n bytes"
        }
        if ($targets[$t] -eq '.exe') {
            Assert-Noma ((Invoke-NomaTest $demo '') -ceq $hello) "$t demo"
            Assert-Noma ((Invoke-NomaTest $compiler 'run tests/core.noma') -ceq "ok`n") "$t language tests"
        }
    }

    # Fixed samples keep syntax tests independent of the compiler's checksum logic.
    $invalid = Get-Content -LiteralPath tests/fixtures/errors.json -Encoding UTF8 -Raw | ConvertFrom-Json
    $raw = Join-Path $root 'build/invalid.txt'
    foreach ($case in $invalid) {
        [IO.File]::WriteAllText($raw, $case.source, $utf8)
        Invoke-NomaTest $exe 'check build/invalid.txt' $case.message | Out-Null
    }
    [IO.File]::WriteAllBytes($raw, [byte[]](255,10))
    Invoke-NomaTest $exe 'check build/invalid.txt' 'invalid UTF-8' | Out-Null
    [IO.File]::WriteAllText($raw, "print(1)`nprint(2)`n", $utf8)
    Invoke-NomaTest $exe 'run build/invalid.txt' 'missing line tag' | Out-Null
    $data = [IO.File]::ReadAllBytes((Join-Path $root 'tests/fixtures/rows.noma'))
    foreach ($i in 0, 6, 10, 31, 39, 64) {
        $copy = $data.Clone()
        $copy[$i] = $copy[$i] -bxor 1
        [IO.File]::WriteAllBytes($raw, $copy)
        Invoke-NomaTest $exe 'run build/invalid.txt' 'checksum mismatch' | Out-Null
    }
    [IO.File]::WriteAllBytes($raw, $data[0..32])
    Invoke-NomaTest $exe 'check build/invalid.txt' 'checksum mismatch' | Out-Null
    [IO.File]::WriteAllBytes($raw, $data[0..65])
    Invoke-NomaTest $exe 'check build/invalid.txt' 'checksum mismatch' | Out-Null
    # Both swapped lines are non-final, so the line number alone must catch the swap.
    $lines = [IO.File]::ReadAllLines((Join-Path $root 'tests/fixtures/rows.noma'), $utf8)
    [IO.File]::WriteAllText($raw, ($lines[1,0,2] -join "`n") + "`n", $utf8)
    $actual = Invoke-NomaTest $exe 'run build/invalid.txt' 'line 1: line checksum mismatch'
    Assert-Noma ($actual -ceq '') 'Swapped lines must fail before any output'
    Write-Output "$script:checks checks passed"
} finally {
    Pop-Location
}
