//
//  SCPAlipayPlusDetails.h
//  StripeTerminal
//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Contains details about an Alipay+ payment.
 */
NS_SWIFT_NAME(AlipayPlusDetails)
@interface SCPAlipayPlusDetails : NSObject

/** ID of the location where this Terminal payment was processed. */
@property (nonatomic, nullable, readonly) NSString *location;

/** ID of the reader used to process this Terminal payment. */
@property (nonatomic, nullable, readonly) NSString *reader;

/**
 You cannot directly instantiate this class.
 */
- (instancetype)init NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
