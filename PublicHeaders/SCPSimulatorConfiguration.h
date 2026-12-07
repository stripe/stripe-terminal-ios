//
//  SCPSimulatorConfiguration.h
//  StripeTerminal
//
//  Created by Brian Cooke on 5/29/20.
//  Copyright © 2020 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

#import <StripeTerminal/SCPSimulatedCard.h>
#import <StripeTerminal/SCPSimulatedCollectInputsResult.h>
#import <StripeTerminal/SCPSimulatedOfflineModeConfiguration.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The simulated result of an on-reader surcharge consent request.

 The simulated reader does not present a consent screen. Set this on
 `SCPSimulatorConfiguration` to choose the result.
 */
typedef NS_ENUM(NSUInteger, SCPSimulatedSurchargeConsentResult) {
    /**
     The cardholder accepts the surcharge. This is the default.
     */
    SCPSimulatedSurchargeConsentResultAccepted,
    /**
     The cardholder declines the surcharge.
     */
    SCPSimulatedSurchargeConsentResultDeclined,
    /**
     The surcharge consent request times out.
     */
    SCPSimulatedSurchargeConsentResultTimeout,
} NS_SWIFT_NAME(SimulatedSurchargeConsentResult);

/**
 Simulator specific configurations you can set to test your integration's
 behavior in different scenarios. We recommend changing these properties during
 testing to ensure your app works as expected for different reader updates
 and for different presented cards.

 Do not create new instances of this class. Instead, set the properties via
 `SCPTerminal.shared.simulatorConfiguration`.
 */
NS_SWIFT_NAME(SimulatorConfiguration)
@interface SCPSimulatorConfiguration : NSObject

/**
 Create a SCPSimulatedCard and set it on the shared configuration object to
 test your integration with different card brands and in error scenarios.

 @note Simulated Internet reader refunds do not use the specified simulated card.

 @see https://stripe.com/docs/terminal/testing#simulated-test-cards
 */
@property (nonatomic, readwrite) SCPSimulatedCard *simulatedCard;

/**
 Set this to simulate a Terminal configuration object with this fixed tip
 amount for all currencies.
 */
@property (nonatomic, readwrite, nullable) NSNumber *simulatedTipAmount;

/**
 Set this to simulate a Terminal configuration object with offline mode enabled.
 */
@property (nonatomic, readwrite) BOOL offlineEnabled;

/**
 Sets the behavior for simulating input collection
 */
@property (nonatomic, readwrite, nullable) SCPSimulatedCollectInputsResult *simulatedCollectInputsResult;

/**
 The simulated surcharge consent result used when confirming a payment on a
 simulated reader.

 This value is only used when surcharge consent collection is enabled and the
 surcharge amount is greater than 0. The simulated reader does not present a
 consent screen. The default is `SCPSimulatedSurchargeConsentResultAccepted`.

 @see https://docs.stripe.com/terminal/references/testing?terminal-sdk-platform=ios#simulated-reader
 */
@property (nonatomic, assign) SCPSimulatedSurchargeConsentResult simulatedSurchargeConsentResult;

/**
 You cannot directly instantiate this class.
 Set exposed properties via `SCPTerminal.shared.simulatorConfiguration`
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 You cannot directly instantiate this class.
 Set exposed properties via `SCPTerminal.shared.simulatorConfiguration`
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
