//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>
#import <StripeTerminal/SCPPaymentIntentHookInputTaxParameters.h>

NS_ASSUME_NONNULL_BEGIN

/** Inputs supplied to the PaymentIntent's hooks. */
NS_SWIFT_NAME(PaymentIntentHookInputsParameters)
@interface SCPPaymentIntentHookInputsParameters : NSObject <NSCopying>

/** Stripe Tax input for this payment. Defaults to nil. */
@property (nonatomic, nullable, readonly) SCPPaymentIntentHookInputTaxParameters *tax;

/// Use SCPPaymentIntentHookInputsParametersBuilder.
- (instancetype)init NS_UNAVAILABLE;
/// Use SCPPaymentIntentHookInputsParametersBuilder.
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builds the PaymentIntent hook inputs. */
NS_SWIFT_NAME(PaymentIntentHookInputsParametersBuilder)
@interface SCPPaymentIntentHookInputsParametersBuilder : SCPBuilder <SCPPaymentIntentHookInputsParameters *>

/** Sets the Stripe Tax input. */
- (SCPPaymentIntentHookInputsParametersBuilder *)setTax:(SCPPaymentIntentHookInputTaxParameters *)tax;
@end

NS_ASSUME_NONNULL_END
