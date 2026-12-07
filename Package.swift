// swift-tools-version:5.7
import PackageDescription

let package = Package(
  name: "StripeTerminal",
    platforms: [
      .iOS(.v16)
    ],
  products: [
    .library(
        name: "StripeTerminal",
        targets: ["StripeTerminal"]
    )
  ],
  targets: [
    .binaryTarget(
      name: "StripeTerminal",
      url: "https://github.com/stripe/stripe-terminal-ios/releases/download/6.2.0/StripeTerminal.xcframework.zip",
      checksum: "4396c7ed70424dbb6328d060df254ee4f96bcf336a963ce973e3a62b3ad8846a"
    )
  ]
)
