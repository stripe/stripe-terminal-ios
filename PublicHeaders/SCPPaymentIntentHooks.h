//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPPaymentIntentHookInputs.h>

NS_ASSUME_NONNULL_BEGIN

/** Hook configuration persisted on a PaymentIntent. */
NS_SWIFT_NAME(PaymentIntentHooks)
@interface SCPPaymentIntentHooks : NSObject <NSCopying>

/**
 Inputs persisted for this PaymentIntent's hooks.
 Nil if the response contains no hook inputs.
 */
@property (nonatomic, nullable, readonly) SCPPaymentIntentHookInputs *inputs;

/** Returned by the SDK; you cannot directly instantiate this class. */
- (instancetype)init NS_UNAVAILABLE;
/** Returned by the SDK; you cannot directly instantiate this class. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
