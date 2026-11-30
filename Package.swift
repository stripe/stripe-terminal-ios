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
      url: "https://github.com/stripe/stripe-terminal-ios/releases/download/6.1.0/StripeTerminal.xcframework.zip",
      checksum: "abb56a76ef44af37dbe02a016a0c6af65ea83c2527432399f5f92511c440b107"
    )
  ]
)
