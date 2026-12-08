//
//  SCPDeclinedLineItems.h
//  StripeTerminal
//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/** Line items declined by a local Fleet restriction or the card issuer. */
NS_SWIFT_NAME(DeclinedLineItems)
@interface SCPDeclinedLineItems : NSObject <NSCopying>
/** The product codes of the declined line items. */
@property (nonatomic, copy, readonly) NSArray<NSString *> *productCodes;
/** You cannot directly instantiate `SCPDeclinedLineItems`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPDeclinedLineItems`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
