//
//  SCPCardholderMessage.h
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
 Where a cardholder message must be shown.
 */
typedef NS_ENUM(NSUInteger, SCPCardholderMessageDestination) {
    /// Print the message on the cardholder receipt.
    SCPCardholderMessageDestinationCardholderReceipt,

    /// Print the message on the merchant receipt.
    SCPCardholderMessageDestinationMerchantReceipt,

    /// Display the message on the point of sale.
    SCPCardholderMessageDestinationPointOfSale,
} NS_SWIFT_NAME(CardholderMessageDestination);

/**
 A message from the card issuer to show to the cardholder, and where it must be shown.

 @see https://stripe.com/docs/api/charges/object#charge_object-payment_method_details-card_present-receipt
 */
NS_SWIFT_NAME(CardholderMessage)
@interface SCPCardholderMessage : NSObject <NSCopying>

/**
 The message from the card issuer, such as the remaining balance.
 */
@property (nonatomic, nullable, readonly) NSString *value;

/**
 Where the message must be printed or displayed. An empty list means the message must not be shown.
 Each entry is an `SCPCardholderMessageDestination` wrapped in an NSNumber.
 */
@property (nonatomic, readonly) NSArray<NSNumber *> *destinations;

/**
 You cannot directly instantiate this class.
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 You cannot directly instantiate this class.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
