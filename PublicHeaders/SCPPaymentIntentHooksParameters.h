//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>
#import <StripeTerminal/SCPPaymentIntentHookInputsParameters.h>

NS_ASSUME_NONNULL_BEGIN

/** Hook configuration supplied when creating a PaymentIntent. */
NS_SWIFT_NAME(PaymentIntentHooksParameters)
@interface SCPPaymentIntentHooksParameters : NSObject <NSCopying>

/** Inputs supplied to the hooks. Defaults to nil. */
@property (nonatomic, nullable, readonly) SCPPaymentIntentHookInputsParameters *inputs;

/// Use SCPPaymentIntentHooksParametersBuilder.
- (instancetype)init NS_UNAVAILABLE;
/// Use SCPPaymentIntentHooksParametersBuilder.
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builds the PaymentIntent hook configuration. */
NS_SWIFT_NAME(PaymentIntentHooksParametersBuilder)
@interface SCPPaymentIntentHooksParametersBuilder : SCPBuilder <SCPPaymentIntentHooksParameters *>

/** Sets the hook inputs. */
- (SCPPaymentIntentHooksParametersBuilder *)setInputs:(SCPPaymentIntentHookInputsParameters *)inputs;
@end

NS_ASSUME_NONNULL_END
