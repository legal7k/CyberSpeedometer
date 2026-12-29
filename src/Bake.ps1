Add-Type -AssemblyName System.Drawing
Add-Type -ReferencedAssemblies System.Drawing.Common,System.Drawing.Primitives,System.Private.Windows.Core,System.Private.Windows.GdiPlus -Path "$PSScriptRoot/DashArt.cs"
[DashArt]::Bake("$PSScriptRoot/../scripts/CyberSpeedometer/v25")


