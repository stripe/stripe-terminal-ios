//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/** Fleet data for a line item. */
NS_SWIFT_NAME(LineItemFleetData)
@interface SCPLineItemFleetData : NSObject <NSCopying>
/** The type of product purchased at this line item. */
@property (nonatomic, copy, nullable, readonly) NSString *productType;
/** The type of service received at the acceptor location. */
@property (nonatomic, copy, nullable, readonly) NSString *serviceType;
/** You cannot directly instantiate `SCPLineItemFleetData`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPLineItemFleetData`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** EV charging data for a line item. */
NS_SWIFT_NAME(LineItemEvCharging)
@interface SCPLineItemEvCharging : NSObject <NSCopying>
/** The type of connector used for the charging session. */
@property (nonatomic, copy, nullable, readonly) NSString *connectorType;
/** The maximum power dispensed during the session, in kilowatts. */
@property (nonatomic, copy, nullable, readonly) NSNumber *maximumPowerDispensedKw;
/** The station's power output capacity, in kilowatts. */
@property (nonatomic, copy, nullable, readonly) NSNumber *chargingPowerOutputCapacityKw;
/**
 The date and time the charging session started. The API represents this
 value as seconds since the Unix epoch.
 */
@property (nonatomic, copy, nullable, readonly) NSDate *chargingStartedAt;
/**
 The date and time the charging session ended. The API represents this value
 as seconds since the Unix epoch.
 */
@property (nonatomic, copy, nullable, readonly) NSDate *chargingEndedAt;
/** The estimated distance added to the vehicle, in kilometers or miles. */
@property (nonatomic, copy, nullable, readonly) NSNumber *estimatedRangeAdded;
/** The estimated distance remaining in the vehicle, in kilometers or miles. */
@property (nonatomic, copy, nullable, readonly) NSNumber *estimatedRangeLeft;
/** The carbon footprint avoided by the session, in grams of CO2. */
@property (nonatomic, copy, nullable, readonly) NSNumber *carbonFootprintAvoidedGramsCo2;
/** You cannot directly instantiate `SCPLineItemEvCharging`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPLineItemEvCharging`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Tax on a PaymentIntent line item.
 */
NS_SWIFT_NAME(LineItemTax)
@interface SCPLineItemTax : NSObject <NSCopying>

/**
 Total tax in the currency's smallest unit.
 */
@property (nonatomic, readonly) NSUInteger totalTaxAmount;

/**
 You cannot directly instantiate `SCPLineItemTax`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItemTax`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Line item details for the card payment method.
 */
NS_SWIFT_NAME(LineItemCard)
@interface SCPLineItemCard : NSObject <NSCopying>

/**
 An identifier that categorizes the purchased items using a standardized
 commodity scheme such as UNSPSC, NAICS, or NAPCS.
 */
@property (nonatomic, copy, nullable, readonly) NSString *commodityCode;
/** Fleet data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemFleetData *fleetData;
/** EV charging data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemEvCharging *evCharging;

/**
 You cannot directly instantiate `SCPLineItemCard`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItemCard`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Line item details for the card_present payment method.
 */
NS_SWIFT_NAME(LineItemCardPresent)
@interface SCPLineItemCardPresent : NSObject <NSCopying>

/**
 An identifier that categorizes the purchased items using a standardized
 commodity scheme such as UNSPSC, NAICS, or NAPCS.
 */
@property (nonatomic, copy, nullable, readonly) NSString *commodityCode;
/** Fleet data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemFleetData *fleetData;
/** EV charging data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemEvCharging *evCharging;

/**
 You cannot directly instantiate `SCPLineItemCardPresent`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItemCardPresent`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Payment method-specific information for a line item.
 */
NS_SWIFT_NAME(LineItemPaymentMethodOptions)
@interface SCPLineItemPaymentMethodOptions : NSObject <NSCopying>

/**
 Details for the card payment method.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemCard *card;

/**
 Details for the card_present payment method.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemCardPresent *cardPresent;

/**
 You cannot directly instantiate `SCPLineItemPaymentMethodOptions`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItemPaymentMethodOptions`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 A product included in a `SCPPaymentIntent`.
 */
NS_SWIFT_NAME(LineItem)
@interface SCPLineItem : NSObject <NSCopying>

/**
 Stripe's identifier for the line item. Nil for payments created offline until
 forwarded.
 */
@property (nonatomic, copy, nullable, readonly) NSString *stripeId NS_SWIFT_NAME(id);

/**
 Name of the product.
 */
@property (nonatomic, copy, readonly) NSString *productName;

/**
 Unit cost in the currency's smallest unit.
 */
@property (nonatomic, readonly) NSUInteger unitCost;

/**
 Decimal places implied by unitCost. Nil defaults to zero; supported values are
 zero and one.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *unitCostPrecision;

/**
 Number of units.
 */
@property (nonatomic, readonly) NSUInteger quantity;

/**
 Product code, such as an SKU.
 */
@property (nonatomic, copy, nullable, readonly) NSString *productCode;

/**
 Unit of measure for the product.
 */
@property (nonatomic, copy, nullable, readonly) NSString *unitOfMeasure;

/**
 Decimal places implied by quantity. Nil defaults to zero.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *quantityPrecision;

/**
 Line item discount in the currency's smallest unit.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *discountAmount;

/**
 Tax on the line item.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemTax *tax;

/**
 Payment method-specific details for the line item.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemPaymentMethodOptions *paymentMethodOptions;

/**
 You cannot directly instantiate `SCPLineItem`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItem`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 The expanded page of products in a `SCPPaymentIntent`.
 */
NS_SWIFT_NAME(LineItemList)
@interface SCPLineItemList : NSObject <NSCopying>

/**
 Products in this page. The API returns up to ten inline items.
 */
@property (nonatomic, copy, readonly) NSArray<SCPLineItem *> *data;

/**
 Whether additional items exist. Retrieve further pages using your backend; the
 Terminal SDK does not support line item pagination.
 */
@property (nonatomic, readonly) BOOL hasMore;

/**
 You cannot directly instantiate `SCPLineItemList`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPLineItemList`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
