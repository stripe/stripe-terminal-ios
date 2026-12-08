//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>

NS_ASSUME_NONNULL_BEGIN

@class SCPLineItemFleetDataParameters, SCPLineItemEvChargingParameters;

/**
 Tax on a line item. Set using
 `SCPLineItemParametersBuilder.setTotalTaxAmount:`.
 */
NS_SWIFT_NAME(LineItemTaxParameters)
@interface SCPLineItemTaxParameters : NSObject <NSCopying>

/**
 Total tax in the currency's smallest unit, greater than or equal to zero.
 Required for L3 rates. Mutually exclusive with tax on the entire payment's
 amount details.
 */
@property (nonatomic, readonly) NSUInteger totalTaxAmount;

/**
 Use `SCPLineItemParametersBuilder.setTotalTaxAmount:`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPLineItemParametersBuilder.setTotalTaxAmount:`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Line item details for the card payment method. Use
 `SCPLineItemCardParametersBuilder` to create an instance.
 */
NS_SWIFT_NAME(LineItemCardParameters)
@interface SCPLineItemCardParameters : NSObject <NSCopying>

/**
 A code categorizing the product using a standard such as UNSPSC, NAICS, or
 NAPCS.
 */
@property (nonatomic, copy, nullable, readonly) NSString *commodityCode;

/** Fleet data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemFleetDataParameters *fleetDataParameters;

/** EV charging data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemEvChargingParameters *evChargingParameters;

/**
 Use `SCPLineItemCardParametersBuilder`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPLineItemCardParametersBuilder`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder for `SCPLineItemCardParameters`.
 */
NS_SWIFT_NAME(LineItemCardParametersBuilder)
@interface SCPLineItemCardParametersBuilder : SCPBuilder <SCPLineItemCardParameters *>

/**
 Sets the standardized commodity code for the product.

 @see `SCPLineItemCardParameters.commodityCode`
 */
- (instancetype)setCommodityCode:(nullable NSString *)commodityCode;

/** Sets Fleet data for this line item. */
- (instancetype)setFleetDataParameters:(nullable SCPLineItemFleetDataParameters *)fleetDataParameters;

/** Sets EV charging data for this line item. */
- (instancetype)setEvChargingParameters:(nullable SCPLineItemEvChargingParameters *)evChargingParameters;

/**
 Builds the line item's payment method details.
 */
- (SCPLineItemCardParameters *)build:(NSError **)error;

@end

/**
 Line item details for the card_present payment method. Use
 `SCPLineItemCardPresentParametersBuilder` to create an instance.
 */
NS_SWIFT_NAME(LineItemCardPresentParameters)
@interface SCPLineItemCardPresentParameters : NSObject <NSCopying>

/**
 A code categorizing the product using a standard such as UNSPSC, NAICS, or
 NAPCS.
 */
@property (nonatomic, copy, nullable, readonly) NSString *commodityCode;

/** Fleet data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemFleetDataParameters *fleetDataParameters;

/** EV charging data for this line item. */
@property (nonatomic, strong, nullable, readonly) SCPLineItemEvChargingParameters *evChargingParameters;

/**
 Use `SCPLineItemCardPresentParametersBuilder`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPLineItemCardPresentParametersBuilder`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder for `SCPLineItemCardPresentParameters`.
 */
NS_SWIFT_NAME(LineItemCardPresentParametersBuilder)
@interface SCPLineItemCardPresentParametersBuilder : SCPBuilder <SCPLineItemCardPresentParameters *>

/**
 Sets the standardized commodity code for the product.

 @see `SCPLineItemCardPresentParameters.commodityCode`
 */
- (instancetype)setCommodityCode:(nullable NSString *)commodityCode;

/** Sets Fleet data for this line item. */
- (instancetype)setFleetDataParameters:(nullable SCPLineItemFleetDataParameters *)fleetDataParameters;

/** Sets EV charging data for this line item. */
- (instancetype)setEvChargingParameters:(nullable SCPLineItemEvChargingParameters *)evChargingParameters;

/**
 Builds the line item's payment method details.
 */
- (SCPLineItemCardPresentParameters *)build:(NSError **)error;

@end

/**
 Fleet data for a line item.

 @see https://docs.stripe.com/payments/fleet
 */
NS_SWIFT_NAME(LineItemFleetDataParameters)
@interface SCPLineItemFleetDataParameters : NSObject <NSCopying>
/** The type of product being purchased at this line item. */
@property (nonatomic, copy, readonly) NSString *productType;
/** The type of service received at the acceptor location. */
@property (nonatomic, copy, nullable, readonly) NSString *serviceType;
/** Use `SCPLineItemFleetDataParametersBuilder`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPLineItemFleetDataParametersBuilder`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builder for `SCPLineItemFleetDataParameters`. */
NS_SWIFT_NAME(LineItemFleetDataParametersBuilder)
@interface SCPLineItemFleetDataParametersBuilder : SCPBuilder <SCPLineItemFleetDataParameters *>
/**
 Initializes the builder with the required product type.

 @param productType The Fleet product type for this line item. Supported values may expand; see the Fleet integration guide.
 @see https://docs.stripe.com/payments/fleet
 */
- (instancetype)initWithProductType:(NSString *)productType NS_DESIGNATED_INITIALIZER;
/** Use `initWithProductType:` to create a builder. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `initWithProductType:` to create a builder. */
+ (instancetype)new NS_UNAVAILABLE;
/** Sets the type of product being purchased at this line item. */
- (instancetype)setProductType:(NSString *)productType;
/** Sets the type of service received at the acceptor location. */
- (instancetype)setServiceType:(nullable NSString *)serviceType;
/** Builds the line item Fleet data. */
- (SCPLineItemFleetDataParameters *)build:(NSError **)error;
@end

/**
 EV charging data for a line item.

 @see https://docs.stripe.com/payments/fleet
 */
NS_SWIFT_NAME(LineItemEvChargingParameters)
@interface SCPLineItemEvChargingParameters : NSObject <NSCopying>
/** The type of connector used for the charging session. */
@property (nonatomic, copy, readonly) NSString *connectorType;
/** The maximum power dispensed during the session, in kilowatts. */
@property (nonatomic, readonly) NSUInteger maximumPowerDispensedKw;
/** The station's power output capacity, in kilowatts. */
@property (nonatomic, readonly) NSUInteger chargingPowerOutputCapacityKw;
/** The time the charging session started. */
@property (nonatomic, copy, readonly) NSDate *chargingStartedAt;
/** The time the charging session ended. */
@property (nonatomic, copy, readonly) NSDate *chargingEndedAt;
/** The estimated distance added to the vehicle, in kilometers or miles. */
@property (nonatomic, copy, nullable, readonly) NSNumber *estimatedRangeAdded;
/** The estimated distance remaining in the vehicle, in kilometers or miles. */
@property (nonatomic, copy, nullable, readonly) NSNumber *estimatedRangeLeft;
/** The carbon footprint avoided by the session, in grams of CO2. */
@property (nonatomic, copy, nullable, readonly) NSNumber *carbonFootprintAvoidedGramsCo2;
/** Use `SCPLineItemEvChargingParametersBuilder`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPLineItemEvChargingParametersBuilder`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builder for `SCPLineItemEvChargingParameters`. */
NS_SWIFT_NAME(LineItemEvChargingParametersBuilder)
@interface SCPLineItemEvChargingParametersBuilder : SCPBuilder <SCPLineItemEvChargingParameters *>
/**
 Initializes the builder with the required connector, power, and session details.

 @param connectorType Connector used for the charging session.
 @param maximumPowerDispensedKw Maximum power dispensed during the session, in kilowatts (kW).
 @param chargingPowerOutputCapacityKw Charging station power output capacity, in kilowatts (kW).
 @param chargingStartedAt Date and time the charging session started. It is serialized as Unix seconds and must be within one year of now.
 @param chargingEndedAt Date and time the charging session ended. It is serialized as Unix seconds, must be within one year of now, and must be greater than or equal to `chargingStartedAt`.
 @see https://docs.stripe.com/payments/fleet
 */
- (instancetype)initWithConnectorType:(NSString *)connectorType
              maximumPowerDispensedKw:(NSUInteger)maximumPowerDispensedKw
        chargingPowerOutputCapacityKw:(NSUInteger)chargingPowerOutputCapacityKw
                    chargingStartedAt:(NSDate *)chargingStartedAt
                      chargingEndedAt:(NSDate *)chargingEndedAt NS_DESIGNATED_INITIALIZER;
/** Use the designated initializer to create a builder. */
- (instancetype)init NS_UNAVAILABLE;
/** Use the designated initializer to create a builder. */
+ (instancetype)new NS_UNAVAILABLE;
/** Sets the estimated distance added to the vehicle, in kilometers or miles. */
- (instancetype)setEstimatedRangeAdded:(NSUInteger)estimatedRangeAdded;
/** Sets the estimated distance remaining in the vehicle, in kilometers or miles. */
- (instancetype)setEstimatedRangeLeft:(NSUInteger)estimatedRangeLeft;
/** Sets the carbon footprint avoided by the session, in grams of CO2. */
- (instancetype)setCarbonFootprintAvoidedGramsCo2:(NSUInteger)carbonFootprintAvoidedGramsCo2;
/** Builds the line item EV charging data. */
- (SCPLineItemEvChargingParameters *)build:(NSError **)error;
@end

/**
 Payment method-specific information for a line item. Use
 `SCPLineItemPaymentMethodOptionsParametersBuilder` to create an instance.
 */
NS_SWIFT_NAME(LineItemPaymentMethodOptionsParameters)
@interface SCPLineItemPaymentMethodOptionsParameters : NSObject <NSCopying>

/**
 Details for the card payment method.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemCardParameters *cardParameters;

/**
 Details for the card_present payment method.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemCardPresentParameters *cardPresentParameters;

/**
 Use `SCPLineItemPaymentMethodOptionsParametersBuilder`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPLineItemPaymentMethodOptionsParametersBuilder`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder for `SCPLineItemPaymentMethodOptionsParameters`.
 */
NS_SWIFT_NAME(LineItemPaymentMethodOptionsParametersBuilder)
@interface SCPLineItemPaymentMethodOptionsParametersBuilder : SCPBuilder <SCPLineItemPaymentMethodOptionsParameters *>

/**
 Sets details for the card payment method.

 @see `SCPLineItemPaymentMethodOptionsParameters.cardParameters`
 */
- (instancetype)setCardParameters:(nullable SCPLineItemCardParameters *)cardParameters;

/**
 Sets details for the card_present payment method.

 @see `SCPLineItemPaymentMethodOptionsParameters.cardPresentParameters`
 */
- (instancetype)setCardPresentParameters:(nullable SCPLineItemCardPresentParameters *)cardPresentParameters;

/**
 Builds the payment method-specific details.
 */
- (SCPLineItemPaymentMethodOptionsParameters *)build:(NSError **)error;

@end

/**
 A product included in a `SCPPaymentIntent`. Use `SCPLineItemParametersBuilder`
 to create an instance.
 */
NS_SWIFT_NAME(LineItemParameters)
@interface SCPLineItemParameters : NSObject <NSCopying>

/**
 Product name, up to 1024 characters. Required for L3 rates. For card payments,
 this field is truncated to 26 alphanumeric characters before it is sent to
 card networks. For PayPal, it is truncated to 127 characters.
 */
@property (nonatomic, copy, readonly) NSString *productName;

/**
 Unit cost in the currency's smallest unit. Required for L3 rates and greater
 than or equal to zero.
 */
@property (nonatomic, readonly) NSUInteger unitCost;

/**
 Decimal places implied by `unitCost`. For example, if `unitCost` is 4999 and
 the precision is 1, the actual unit cost is 499.9 in the smallest currency
 unit. Defaults to zero and must be zero or one.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *unitCostPrecision;

/**
 Number of items. Required for L3 rates and greater than zero.
 */
@property (nonatomic, readonly) NSUInteger quantity;

/**
 Product code, such as an SKU, up to 12 characters. Required for L3 rates.
 */
@property (nonatomic, copy, nullable, readonly) NSString *productCode;

/**
 Unit of measure, up to 12 alphanumeric characters. Required for L3 rates.
 */
@property (nonatomic, copy, nullable, readonly) NSString *unitOfMeasure;

/**
 Decimal places implied by `quantity`. For example, if `quantity` is 10000 and
 the precision is 2, the actual quantity is 100.00. Defaults to zero.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *quantityPrecision;

/**
 The discount applied to this line item in the currency's smallest unit,
 greater than zero. Omit when there is no discount. This field is mutually
 exclusive with the PaymentIntent's `amount_details.discount_amount` field.

 @see https://docs.stripe.com/api/payment_intents/create#create_payment_intent-amount_details-discount_amount
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *discountAmount;

/**
 Tax on this line item.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemTaxParameters *taxParameters;

/**
 Payment method-specific details for this line item.
 */
@property (nonatomic, copy, nullable, readonly) SCPLineItemPaymentMethodOptionsParameters *paymentMethodOptionsParameters;

/**
 Use `SCPLineItemParametersBuilder`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPLineItemParametersBuilder`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder for `SCPLineItemParameters`.
 */
NS_SWIFT_NAME(LineItemParametersBuilder)
@interface SCPLineItemParametersBuilder : SCPBuilder <SCPLineItemParameters *>

/**
 Initializes the builder with the required product details.
 */
- (instancetype)initWithProductName:(NSString *)productName
                           unitCost:(NSUInteger)unitCost
                           quantity:(NSUInteger)quantity NS_DESIGNATED_INITIALIZER;

/**
 Use the initializer with product details.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use the initializer with product details.
 */
+ (instancetype)new NS_UNAVAILABLE;

/**
 Sets the product name.

 @see `SCPLineItemParameters.productName`
 */
- (instancetype)setProductName:(NSString *)productName;

/**
 Sets the unit cost in the currency's smallest unit.

 @see `SCPLineItemParameters.unitCost`
 */
- (instancetype)setUnitCost:(NSUInteger)unitCost;

/**
 @see `SCPLineItemParameters.unitCostPrecision`
 */
- (instancetype)setUnitCostPrecision:(NSUInteger)unitCostPrecision;

/**
 Sets the quantity.

 @see `SCPLineItemParameters.quantity`
 */
- (instancetype)setQuantity:(NSUInteger)quantity;

/**
 Sets the product code, such as an SKU.

 @see `SCPLineItemParameters.productCode`
 */
- (instancetype)setProductCode:(nullable NSString *)productCode;

/**
 Sets the unit of measure.

 @see `SCPLineItemParameters.unitOfMeasure`
 */
- (instancetype)setUnitOfMeasure:(nullable NSString *)unitOfMeasure;

/**
 @see `SCPLineItemParameters.quantityPrecision`
 */
- (instancetype)setQuantityPrecision:(NSUInteger)quantityPrecision;

/**
 Sets the line item's discount in the currency's smallest unit.

 @see `SCPLineItemParameters.discountAmount`
 */
- (instancetype)setDiscountAmount:(NSUInteger)discountAmount;

/**
 Sets the line item's total tax in the currency's smallest unit.

 @see `SCPLineItemParameters.taxParameters`
 */
- (instancetype)setTotalTaxAmount:(NSUInteger)totalTaxAmount;

/**
 Sets payment method-specific details for this line item.

 @see `SCPLineItemParameters.paymentMethodOptionsParameters`
 */
- (instancetype)setPaymentMethodOptionsParameters:(nullable SCPLineItemPaymentMethodOptionsParameters *)paymentMethodOptionsParameters;

/**
 Builds an immutable instance with the supplied product details.
 */
- (SCPLineItemParameters *)build:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
