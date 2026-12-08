//
//  SCPPaymentDetails.h
//  StripeTerminal
//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <StripeTerminal/SCPFleetData.h>

NS_ASSUME_NONNULL_BEGIN

/** Response details associated with a PaymentIntent. */
NS_SWIFT_NAME(PaymentDetails)
@interface SCPPaymentDetails : NSObject <NSCopying>
/** Fleet data entries for this PaymentIntent, in API order. */
@property (nonatomic, copy, nullable, readonly) NSArray<SCPFleetData *> *fleetData;
/** You cannot directly instantiate `SCPPaymentDetails`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPPaymentDetails`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
