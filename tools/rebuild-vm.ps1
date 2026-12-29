# Only for rebuilding the VM after changes to its C sources. Uses Clang, LLD and the Windows SDK.
$ErrorActionPreference = 'Stop'
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    New-Item -ItemType Directory -Force -Path build | Out-Null
    $sdk = Get-ChildItem -Path "${env:ProgramFiles(x86)}\Windows Kits\10\Lib\*\um" |
        Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
    if (!$sdk) { throw 'Windows SDK not found' }
    $targets = [ordered]@{
        x64 = 'x86_64-windows-msvc'
        '386' = 'i686-windows-msvc'
        arm = 'armv7-linux-gnueabihf'
        wasm = 'wasm32-wasi'
    }
    $flags = @('-std=c11', '-Oz', '-Wall', '-Wextra', '-ffreestanding', '-fno-stack-protector',
               '-fno-builtin', '-fomit-frame-pointer', '-nostdlib')
    foreach ($t in $targets.Keys) {
        foreach ($size in 16384, 262144) {
            $out = "build/$t-$size.stub"
            $obj = "build/$t.o"
            clang @flags -target $targets[$t] "-DSLOT=$size" -c src/vm.c -o $obj
            if ($LASTEXITCODE) { throw "Compilation failed for $t" }
            if ($t -eq 'arm') {
                ld.lld -static -s -e _start --build-id=none $obj -o $out
            } elseif ($t -eq 'wasm') {
                wasm-ld --strip-all --entry=_start --export=_start --export-memory $obj -o $out
            } else {
                $arch = if ($t -eq '386') { 'x86' } else { 'x64' }
                lld-link /nodefaultlib /entry:entry /subsystem:console /timestamp:0 "/machine:$arch" "/out:$out" $obj "$sdk\$arch\kernel32.lib" "$sdk\$arch\shell32.lib"
            }
            if ($LASTEXITCODE) { throw "Link failed for $out" }
        }
    }
    & .\noma.exe repack src/compiler.noma x64 build/rebuilt.exe
    if ($LASTEXITCODE) { throw 'Packaging the compiler failed' }
    & .\build\rebuilt.exe run tests/core.noma
    if ($LASTEXITCODE) { throw 'Runtime checks failed' }
    Write-Output 'Verified build/rebuilt.exe. The installed compiler was not changed.'
} finally {
    Pop-Location
}
