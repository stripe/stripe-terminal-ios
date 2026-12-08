//
//  SCPFleetDataParameters.h
//  StripeTerminal
//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPAddress.h>
#import <StripeTerminal/SCPBuilder.h>

NS_ASSUME_NONNULL_BEGIN

/** Primary fuel information for a Fleet transaction. */
NS_SWIFT_NAME(FleetPrimaryFuelFieldsParameters)
@interface SCPFleetPrimaryFuelFieldsParameters : NSObject <NSCopying>
/** The fuel brand. */
@property (nonatomic, copy, nullable, readonly) NSString *brand;
/** Use `SCPFleetDataParametersBuilder.setPrimaryFuelBrand:`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPFleetDataParametersBuilder.setPrimaryFuelBrand:`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** VAT and Invoice on Behalf (IOB) details for a Fleet transaction. */
NS_SWIFT_NAME(FleetVatParameters)
@interface SCPFleetVatParameters : NSObject <NSCopying>
/** Indicates the merchant's agreement for Invoice on Behalf (IOB) VAT processing. */
@property (nonatomic, copy, readonly) NSString *iobIndicator;
/** Use `SCPFleetDataParametersBuilder.setIobIndicator:`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPFleetDataParametersBuilder.setIobIndicator:`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Station and acceptor location details for a Fleet transaction. */
NS_SWIFT_NAME(FleetStationParameters)
@interface SCPFleetStationParameters : NSObject <NSCopying>
/** The station URL. */
@property (nonatomic, copy, nullable, readonly) NSString *url;
/** The station phone number. */
@property (nonatomic, copy, nullable, readonly) NSString *phoneNumber;
/** The customer service phone number. */
@property (nonatomic, copy, nullable, readonly) NSString *customerServicePhoneNumber;
/** Additional contact information. */
@property (nonatomic, copy, nullable, readonly) NSString *additionalContactInfo;
/** The station partner identifier. */
@property (nonatomic, copy, nullable, readonly) NSString *partnerIdCode;
/** The station service location. */
@property (nonatomic, strong, nullable, readonly) SCPAddress *address;
/** Use `SCPFleetStationParametersBuilder`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPFleetStationParametersBuilder`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builder for `SCPFleetStationParameters`. */
NS_SWIFT_NAME(FleetStationParametersBuilder)
@interface SCPFleetStationParametersBuilder : SCPBuilder <SCPFleetStationParameters *>
/** Sets the station URL. */
- (instancetype)setUrl:(nullable NSString *)url;
/** Sets the station phone number. */
- (instancetype)setPhoneNumber:(nullable NSString *)phoneNumber;
/** Sets the customer service phone number. */
- (instancetype)setCustomerServicePhoneNumber:(nullable NSString *)customerServicePhoneNumber;
/** Sets additional contact information. */
- (instancetype)setAdditionalContactInfo:(nullable NSString *)additionalContactInfo;
/** Sets the station partner identifier. */
- (instancetype)setPartnerIdCode:(nullable NSString *)partnerIdCode;
/** Sets the station service location. */
- (instancetype)setAddress:(nullable SCPAddress *)address;
/** Builds the station details. */
- (SCPFleetStationParameters *)build:(NSError **)error;
@end

/**
 Fleet data for a PaymentIntent. Use `SCPFleetDataParametersBuilder` to create
 an instance.

 @see https://docs.stripe.com/payments/fleet
 */
NS_SWIFT_NAME(FleetDataParameters)
@interface SCPFleetDataParameters : NSObject <NSCopying>
/** Primary fuel fields for the transaction. */
@property (nonatomic, strong, nullable, readonly) SCPFleetPrimaryFuelFieldsParameters *primaryFuelFieldsParameters;
/** Station and acceptor location details. */
@property (nonatomic, strong, nullable, readonly) SCPFleetStationParameters *fleetStationParameters;
/** VAT and Invoice on Behalf (IOB) details. */
@property (nonatomic, strong, nullable, readonly) SCPFleetVatParameters *fleetVatParameters;
/** Use `SCPFleetDataParametersBuilder`. */
- (instancetype)init NS_UNAVAILABLE;
/** Use `SCPFleetDataParametersBuilder`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Builder for `SCPFleetDataParameters`. */
NS_SWIFT_NAME(FleetDataParametersBuilder)
@interface SCPFleetDataParametersBuilder : SCPBuilder <SCPFleetDataParameters *>
/** Sets the fuel brand. */
- (instancetype)setPrimaryFuelBrand:(nullable NSString *)primaryFuelBrand;
/** Sets station and acceptor location details. */
- (instancetype)setFleetStationParameters:(nullable SCPFleetStationParameters *)fleetStationParameters;
/** Sets the merchant's agreement for Invoice on Behalf (IOB) VAT processing. */
- (instancetype)setIobIndicator:(nullable NSString *)iobIndicator;
/** Builds the Fleet data. */
- (SCPFleetDataParameters *)build:(NSError **)error;
@end

NS_ASSUME_NONNULL_END
