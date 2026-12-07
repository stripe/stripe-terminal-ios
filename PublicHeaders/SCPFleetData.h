//
//  SCPFleetData.h
//  StripeTerminal
//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPAddress.h>

NS_ASSUME_NONNULL_BEGIN

/** Primary fuel fields for a Fleet transaction. */
NS_SWIFT_NAME(FleetPrimaryFuelFields)
@interface SCPFleetPrimaryFuelFields : NSObject <NSCopying>
/** The fuel brand. */
@property (nonatomic, copy, nullable, readonly) NSString *brand;
/** You cannot directly instantiate `SCPFleetPrimaryFuelFields`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPFleetPrimaryFuelFields`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** VAT and Invoice on Behalf (IOB) details for a Fleet transaction. */
NS_SWIFT_NAME(FleetVat)
@interface SCPFleetVat : NSObject <NSCopying>
/** Indicates the merchant's agreement for Invoice on Behalf (IOB) VAT processing. */
@property (nonatomic, copy, nullable, readonly) NSString *iobIndicator;
/** You cannot directly instantiate `SCPFleetVat`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPFleetVat`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/** Station and acceptor location details. */
NS_SWIFT_NAME(FleetStation)
@interface SCPFleetStation : NSObject <NSCopying>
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
@property (nonatomic, strong, nullable, readonly) SCPAddress *serviceLocation;
/** You cannot directly instantiate `SCPFleetStation`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPFleetStation`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Fleet data for a PaymentIntent.

 @see https://docs.stripe.com/payments/fleet
 */
NS_SWIFT_NAME(FleetData)
@interface SCPFleetData : NSObject <NSCopying>
/** Primary fuel fields for the transaction. */
@property (nonatomic, strong, nullable, readonly) SCPFleetPrimaryFuelFields *primaryFuelFields;
/** Station and acceptor location details. */
@property (nonatomic, strong, nullable, readonly) SCPFleetStation *station;
/** VAT and Invoice on Behalf (IOB) details. */
@property (nonatomic, strong, nullable, readonly) SCPFleetVat *vat;
/** You cannot directly instantiate `SCPFleetData`. */
- (instancetype)init NS_UNAVAILABLE;
/** You cannot directly instantiate `SCPFleetData`. */
+ (instancetype)new NS_UNAVAILABLE;
@end

NS_ASSUME_NONNULL_END
