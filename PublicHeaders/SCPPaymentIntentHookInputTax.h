//
// Copyright © 2026 Stripe. All rights reserved.
//
// Use of this SDK is subject to the Stripe Terminal Terms:
// https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/** Stripe Tax calculation linked to a PaymentIntent. */
NS_SWIFT_NAME(PaymentIntentHookInputTax)
@interface SCPPaymentIntentHookInputTax : NSObject <NSCopying>

/** The persisted Stripe Tax calculation ID. */
@property (nonatomic, copy, nullable, readonly) NSString *calculation;

/** Returned by the SDK; you cannot directly instantiate this class. */
- (instancetype)init NS_UNAVAILABLE;
/** Returned by the SDK; you cannot directly instantiate this class. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
