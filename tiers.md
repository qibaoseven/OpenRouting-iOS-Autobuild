| file | min iOS | -mcpu | oldest device |
| --- | --- | --- | --- |
| freeRouting-2.0-a8x.ipa | 14.0 | apple-a8 | iPad Air 2 / mini 4 / iPad 5 / iPhone 6s-7-SE1 |
| freeRouting-2.0-ios17.ipa | 17.0 | apple-a12 | iPhone XS / XR, iPad 6-7 |
| freeRouting-2.0-ios26.ipa | 26.0 | apple-a12 | iPad 8 / iPhone 11 |
| freeRouting-2.0-m4.ipa | 17.0 | apple-m4 | iPad Pro M4 |

Bundle ids: the base tier keeps com.qibaoseven.freeRouting (in-place
upgrade of 1.5); the others are suffixed so all four can live together.

## artifacts/package-m4.log
+ echo '## m4  minOS=17.0  mcpu=apple-m4'
## m4  minOS=17.0  mcpu=apple-m4
  "CFBundleIdentifier" => "com.qibaoseven.freeRouting.m4"
  "MinimumOSVersion" => "17.0"
