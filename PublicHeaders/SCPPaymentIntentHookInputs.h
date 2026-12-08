//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPPaymentIntentHookInputTax.h>

NS_ASSUME_NONNULL_BEGIN

/** Inputs associated with a PaymentIntent hook. */
NS_SWIFT_NAME(PaymentIntentHookInputs)
@interface SCPPaymentIntentHookInputs : NSObject <NSCopying>

/**
 The Stripe Tax input associated with this PaymentIntent.
 Nil if the response contains no Stripe Tax input.
 */
@property (nonatomic, nullable, readonly) SCPPaymentIntentHookInputTax *tax;

/** Returned by the SDK; you cannot directly instantiate this class. */
- (instancetype)init NS_UNAVAILABLE;
/** Returned by the SDK; you cannot directly instantiate this class. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
