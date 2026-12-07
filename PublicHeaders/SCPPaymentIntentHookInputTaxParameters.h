//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Stripe Tax input supplied when creating a PaymentIntent.
 Requires online creation. If the calculation cannot be associated,
 PaymentIntent creation fails.
 */
NS_SWIFT_NAME(PaymentIntentHookInputTaxParameters)
@interface SCPPaymentIntentHookInputTaxParameters : NSObject <NSCopying>

/**
 The ID of a persisted Stripe Tax calculation.

 Create the calculation on your backend and supply the final payment
 amount, including tax, through SCPPaymentIntentParameters.amount.
 This field does not calculate tax or change the payment amount.
 The ID must match `taxcalc_[A-Za-z0-9]+`. Preview calculation IDs are not supported.
 */
@property (nonatomic, copy, readonly) NSString *calculation;

/// Use SCPPaymentIntentHookInputTaxParametersBuilder.
- (instancetype)init NS_UNAVAILABLE;
/// Use SCPPaymentIntentHookInputTaxParametersBuilder.
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builds the Stripe Tax hook input. */
NS_SWIFT_NAME(PaymentIntentHookInputTaxParametersBuilder)
@interface SCPPaymentIntentHookInputTaxParametersBuilder : SCPBuilder <SCPPaymentIntentHookInputTaxParameters *>

/** Initializes the builder with a persisted Stripe Tax calculation ID. */
- (instancetype)initWithCalculation:(NSString *)calculation;

/// Use initWithCalculation:.
- (instancetype)init NS_UNAVAILABLE;
/// Use initWithCalculation:.
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
