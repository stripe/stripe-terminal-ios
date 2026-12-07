//
//  SCPAddress.h
//  StripeTerminal
//
//  Created by Brian Cooke on 6/22/20.
//  Copyright © 2020 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Holds address data associated with a given `SCPLocation`. Create an address
 with `SCPAddressBuilder` or use the `address` property on an `SCPLocation`
 returned by the SDK.

 @see https://stripe.com/docs/api/terminal/locations/object#terminal_location_object-address
 @see `SCPLocation`
 */
NS_SWIFT_NAME(Address)
@interface SCPAddress : NSObject

/**
 The city name
 */
@property (nonatomic, nullable, copy, readonly) NSString *city;

/**
 The country code
 */
@property (nonatomic, nullable, copy, readonly) NSString *country;

/**
 The first line of the address
 */
@property (nonatomic, nullable, copy, readonly) NSString *line1;

/**
 The second line of the address
 */
@property (nonatomic, nullable, copy, readonly) NSString *line2;

/**
 The postal code of the address
 */
@property (nonatomic, nullable, copy, readonly) NSString *postalCode;

/**
 The state of the address
 */
@property (nonatomic, nullable, copy, readonly) NSString *state;

/**
 The town of the address (Japan only)
 */
@property (nonatomic, nullable, copy, readonly) NSString *town;

/**
 You cannot directly instantiate this class.
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 You cannot directly instantiate this class.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/** Builder for `SCPAddress`. */
NS_SWIFT_NAME(AddressBuilder)
@interface SCPAddressBuilder : SCPBuilder <SCPAddress *>

/** Sets address line 1. Pass nil to leave it unspecified. */
- (instancetype)setLine1:(nullable NSString *)line1;

/** Sets address line 2. Pass nil to leave it unspecified. */
- (instancetype)setLine2:(nullable NSString *)line2;

/** Sets the city. Pass nil to leave it unspecified. */
- (instancetype)setCity:(nullable NSString *)city;

/** Sets the state or region. Pass nil to leave it unspecified. */
- (instancetype)setState:(nullable NSString *)state;

/** Sets the postal code. Pass nil to leave it unspecified. */
- (instancetype)setPostalCode:(nullable NSString *)postalCode;

/** Sets the country code. Pass nil to leave it unspecified. */
- (instancetype)setCountry:(nullable NSString *)country;

/** Sets the town. Pass nil to leave it unspecified. */
- (instancetype)setTown:(nullable NSString *)town;

@end

NS_ASSUME_NONNULL_END
