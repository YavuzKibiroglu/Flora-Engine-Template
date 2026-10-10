# Paths to tools
$FXC = "C:\Program Files (x86)\Windows Kits\10\bin\10.0.26100.0\x64\fxc.exe"
$DXC = "$PSScriptRoot\Linking\tools\SPIRV-CROSS\dxc.exe"
$SPIRV_CROSS = "$PSScriptRoot\Linking\tools\SPIRV-CROSS\spirv-cross.exe"

# Output directories
$PC_DIR = "$PSScriptRoot\Flora_PC\assets\shaders"
$XBOX_DIR = "$PSScriptRoot\Flora_XBOX\Assets\shaders"

# Ensure output directories exist
mkdir -Force $PC_DIR | Out-Null
mkdir -Force $XBOX_DIR | Out-Null

# Correct path to where you saved triangle.hlsl:
$SHADER_SRC = "$PSScriptRoot\Flora_Core\Assets\Shaders\triangle.hlsl"

Write-Host "--- Compiling Shaders ---" -ForegroundColor Cyan

# ========================================================
# 1. XBOX (DirectX 11): Compile HLSL directly to SM 5.0 (DXBC .cso)
# ========================================================
Write-Host "1. Compiling for Xbox (DX11 Shader Model 5.0 .cso)..."
& $FXC /nologo /T vs_5_0 /E VSMain /Fo "$XBOX_DIR\triangle_vs.cso" $SHADER_SRC
& $FXC /nologo /T ps_5_0 /E PSMain /Fo "$XBOX_DIR\triangle_ps.cso" $SHADER_SRC

# ========================================================
# 2. PC (OpenGL): HLSL -> SPIR-V (.spv) -> GLSL (.vert / .frag)
# ========================================================
Write-Host "2. Compiling HLSL to SPIR-V bytecode..."
$TEMP_VS_SPV = "$env:TEMP\triangle_vs.spv"
$TEMP_PS_SPV = "$env:TEMP\triangle_ps.spv"

& $DXC -T vs_6_0 -E VSMain -spirv $SHADER_SRC -Fo $TEMP_VS_SPV
& $DXC -T ps_6_0 -E PSMain -spirv $SHADER_SRC -Fo $TEMP_PS_SPV

Write-Host "3. Translating SPIR-V to GLSL text using SPIRV-Cross..."
& $SPIRV_CROSS $TEMP_VS_SPV --version 330 --no-420pack-extension --fixup-clipspace --output "$PC_DIR\triangle.vert"
& $SPIRV_CROSS $TEMP_PS_SPV --version 330 --no-420pack-extension --output "$PC_DIR\triangle.frag"

(Get-Content "$PC_DIR\triangle.frag") -replace 'in_var_', 'out_var_' | Set-Content "$PC_DIR\triangle.frag"

# Clean up temp spv files
Remove-Item $TEMP_VS_SPV, $TEMP_PS_SPV -ErrorAction SilentlyContinue

Write-Host "Done! Shaders generated for PC and Xbox." -ForegroundColor Green