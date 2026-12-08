//
//  SCPPaymentDetailsParameters.h
//  StripeTerminal
//
//  Created by Jocelyn Sun on 10/22/26.
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

#import <StripeTerminal/SCPBuilder.h>
#import <StripeTerminal/SCPFleetDataParameters.h>

NS_ASSUME_NONNULL_BEGIN

/** The type of money-services transaction. */
typedef NS_ENUM(NSUInteger, SCPMoneyServicesTransactionType) {
    /** An account funding transaction. */
    SCPMoneyServicesTransactionTypeAccountFunding,
    /** A debt repayment transaction. */
    SCPMoneyServicesTransactionTypeDebtRepayment,
} NS_SWIFT_NAME(MoneyServicesTransactionType);

/**
 The postal address of a money-services transaction participant.
 */
NS_SWIFT_NAME(MoneyServicesAddress)
@interface SCPMoneyServicesAddress : NSObject
/**
 City, district, suburb, town, or village.
 */
@property (nonatomic, nullable, copy, readonly) NSString *city;
/**
 Two-letter country code (ISO 3166-1 alpha-2).
 */
@property (nonatomic, nullable, copy, readonly) NSString *country;
/**
 Address line 1, such as a street address, PO Box, or company name.
 */
@property (nonatomic, nullable, copy, readonly) NSString *line1;
/**
 Address line 2, such as an apartment, suite, unit, or building.
 */
@property (nonatomic, nullable, copy, readonly) NSString *line2;
/**
 ZIP or postal code.
 */
@property (nonatomic, nullable, copy, readonly) NSString *postalCode;
/**
 State, county, province, or region.
 */
@property (nonatomic, nullable, copy, readonly) NSString *state;
/**
 Use `MoneyServicesAddressBuilder` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `MoneyServicesAddressBuilder` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Builder for `MoneyServicesAddress`.
 */
NS_SWIFT_NAME(MoneyServicesAddressBuilder)
@interface SCPMoneyServicesAddressBuilder : SCPBuilder <SCPMoneyServicesAddress *>
/**
 Sets the city.

 @param city City, district, suburb, town, or village. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setCity:(nullable NSString *)city;
/**
 Sets the country code.

 @param country Two-letter country code (ISO 3166-1 alpha-2). Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setCountry:(nullable NSString *)country;
/**
 Sets address line 1.

 @param line1 Address line 1, such as a street address, PO Box, or company name. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setLine1:(nullable NSString *)line1;
/**
 Sets address line 2.

 @param line2 Address line 2, such as an apartment, suite, unit, or building. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setLine2:(nullable NSString *)line2;
/**
 Sets the postal code.

 @param postalCode ZIP or postal code. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setPostalCode:(nullable NSString *)postalCode;
/**
 Sets the state, county, province, or region.

 @param state State, county, province, or region. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAddressBuilder *)setState:(nullable NSString *)state;
@end

/**
 The date of birth of a money-services transaction participant.
 */
NS_SWIFT_NAME(MoneyServicesDateOfBirth)
@interface SCPMoneyServicesDateOfBirth : NSObject
/**
 Day of birth, from 1 through 31.
 */
@property (nonatomic, readonly) NSInteger day;
/**
 Month of birth, from 1 through 12.
 */
@property (nonatomic, readonly) NSInteger month;
/**
 Four-digit year of birth.
 */
@property (nonatomic, readonly) NSInteger year;
/**
 Creates a date of birth for a transaction participant.

 @param day Day of birth, from 1 through 31.
 @param month Month of birth, from 1 through 12.
 @param year Four-digit year of birth.
 */
- (instancetype)initWithDay:(NSInteger)day
                      month:(NSInteger)month
                       year:(NSInteger)year NS_DESIGNATED_INITIALIZER;
/**
 Use `initWithDay:month:year:` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `initWithDay:month:year:` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Identity details for the sender of an account funding transaction.
 */
NS_SWIFT_NAME(MoneyServicesSenderDetails)
@interface SCPMoneyServicesSenderDetails : NSObject
/**
 The participant’s postal address.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesAddress *address;
/**
 The participant’s date of birth.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesDateOfBirth *dateOfBirth;
/**
 The participant’s email address.
 */
@property (nonatomic, nullable, copy, readonly) NSString *email;
/**
 The participant’s given or first name.
 */
@property (nonatomic, nullable, copy, readonly) NSString *givenName;
/**
 The participant’s phone number.
 */
@property (nonatomic, nullable, copy, readonly) NSString *phone;
/**
 The participant’s surname or family name.
 */
@property (nonatomic, nullable, copy, readonly) NSString *surname;
/**
 Use `MoneyServicesSenderDetailsBuilder` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `MoneyServicesSenderDetailsBuilder` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Builder for `MoneyServicesSenderDetails`.
 */
NS_SWIFT_NAME(MoneyServicesSenderDetailsBuilder)
@interface SCPMoneyServicesSenderDetailsBuilder : SCPBuilder <SCPMoneyServicesSenderDetails *>
/**
 Sets the participant’s postal address.

 @param address The participant’s postal address. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setAddress:(nullable SCPMoneyServicesAddress *)address;
/**
 Sets the participant’s date of birth.

 @param dateOfBirth The participant’s date of birth. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setDateOfBirth:(nullable SCPMoneyServicesDateOfBirth *)dateOfBirth;
/**
 Sets the participant’s email address.

 @param email The participant’s email address. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setEmail:(nullable NSString *)email;
/**
 Sets the participant’s given or first name.

 @param givenName The participant’s given or first name. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setGivenName:(nullable NSString *)givenName;
/**
 Sets the participant’s phone number.

 @param phone The participant’s phone number. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setPhone:(nullable NSString *)phone;
/**
 Sets the participant’s surname or family name.

 @param surname The participant’s surname or family name. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesSenderDetailsBuilder *)setSurname:(nullable NSString *)surname;
@end

/**
 Identity details for the beneficiary of a money-services transaction.
 */
NS_SWIFT_NAME(MoneyServicesBeneficiaryDetails)
@interface SCPMoneyServicesBeneficiaryDetails : NSObject
/**
 An opaque identifier for the beneficiary’s account.
 */
@property (nonatomic, nullable, copy, readonly) NSString *accountReference;
/**
 The participant’s postal address.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesAddress *address;
/**
 The participant’s date of birth.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesDateOfBirth *dateOfBirth;
/**
 The participant’s email address.
 */
@property (nonatomic, nullable, copy, readonly) NSString *email;
/**
 The participant’s given or first name.
 */
@property (nonatomic, nullable, copy, readonly) NSString *givenName;
/**
 The participant’s phone number.
 */
@property (nonatomic, nullable, copy, readonly) NSString *phone;
/**
 The participant’s surname or family name.
 */
@property (nonatomic, nullable, copy, readonly) NSString *surname;
/**
 Use `MoneyServicesBeneficiaryDetailsBuilder` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `MoneyServicesBeneficiaryDetailsBuilder` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Builder for `MoneyServicesBeneficiaryDetails`.
 */
NS_SWIFT_NAME(MoneyServicesBeneficiaryDetailsBuilder)
@interface SCPMoneyServicesBeneficiaryDetailsBuilder : SCPBuilder <SCPMoneyServicesBeneficiaryDetails *>
/**
 Sets the beneficiary’s account reference.

 @param accountReference An opaque identifier for the beneficiary’s account. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setAccountReference:(nullable NSString *)accountReference;
/**
 Sets the participant’s postal address.

 @param address The participant’s postal address. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setAddress:(nullable SCPMoneyServicesAddress *)address;
/**
 Sets the participant’s date of birth.

 @param dateOfBirth The participant’s date of birth. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setDateOfBirth:(nullable SCPMoneyServicesDateOfBirth *)dateOfBirth;
/**
 Sets the participant’s email address.

 @param email The participant’s email address. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setEmail:(nullable NSString *)email;
/**
 Sets the participant’s given or first name.

 @param givenName The participant’s given or first name. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setGivenName:(nullable NSString *)givenName;
/**
 Sets the participant’s phone number.

 @param phone The participant’s phone number. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setPhone:(nullable NSString *)phone;
/**
 Sets the participant’s surname or family name.

 @param surname The participant’s surname or family name. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesBeneficiaryDetailsBuilder *)setSurname:(nullable NSString *)surname;
@end

/**
 Account funding details, including the identity of the sender.
 */
NS_SWIFT_NAME(MoneyServicesAccountFundingParameters)
@interface SCPMoneyServicesAccountFundingParameters : NSObject
/**
 Identity details for the sender of the account funding transaction.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesSenderDetails *senderDetails;
/**
 Use `MoneyServicesAccountFundingParametersBuilder` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `MoneyServicesAccountFundingParametersBuilder` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Builder for `MoneyServicesAccountFundingParameters`.
 */
NS_SWIFT_NAME(MoneyServicesAccountFundingParametersBuilder)
@interface SCPMoneyServicesAccountFundingParametersBuilder : SCPBuilder <SCPMoneyServicesAccountFundingParameters *>
/**
 Sets the sender’s identity details.

 @param senderDetails Identity details for the sender of the account funding transaction. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesAccountFundingParametersBuilder *)setSenderDetails:(nullable SCPMoneyServicesSenderDetails *)senderDetails;
@end

/**
 Details for an account funding or debt repayment transaction.
 */
NS_SWIFT_NAME(MoneyServicesParameters)
@interface SCPMoneyServicesParameters : NSObject
/**
 Account funding details, including information about the sender.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesAccountFundingParameters *accountFunding;
/**
 Identity details for the beneficiary of the transaction.
 */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesBeneficiaryDetails *beneficiaryDetails;
/**
 The type of money-services transaction, or nil when unspecified.

 In Objective-C, the NSNumber contains an `SCPMoneyServicesTransactionType` value.
 In Swift, `transactionType` returns `MoneyServicesTransactionType?`.
 */
@property (nonatomic, nullable, readonly) NSNumber *transactionType NS_REFINED_FOR_SWIFT;
/**
 Use `MoneyServicesParametersBuilder` to create an instance.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `MoneyServicesParametersBuilder` to create an instance.
 */
+ (instancetype)new NS_UNAVAILABLE;
@end

/**
 Builder for `MoneyServicesParameters`.
 */
NS_SWIFT_NAME(MoneyServicesParametersBuilder)
@interface SCPMoneyServicesParametersBuilder : SCPBuilder <SCPMoneyServicesParameters *>
/**
 Sets the account funding details.

 @param accountFunding Account funding details, including information about the sender. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesParametersBuilder *)setAccountFunding:(nullable SCPMoneyServicesAccountFundingParameters *)accountFunding;
/**
 Sets the beneficiary’s identity details.

 @param beneficiaryDetails Identity details for the beneficiary of the transaction. Pass nil to leave this detail unspecified.
 */
- (SCPMoneyServicesParametersBuilder *)setBeneficiaryDetails:(nullable SCPMoneyServicesBeneficiaryDetails *)beneficiaryDetails;
/**
 Sets the transaction type.

 @param transactionType The type of money-services transaction.
 */
- (SCPMoneyServicesParametersBuilder *)setTransactionType:(SCPMoneyServicesTransactionType)transactionType;
@end

/**
 Whether the French meal voucher benefit is enabled for a payment.
 */
typedef NS_ENUM(NSUInteger, SCPFrMealVoucherEnabled) {
    /// Enable the meal voucher benefit if the payment method is eligible.
    SCPFrMealVoucherEnabledIfPaymentMethodIsEligible,

    /// Do not apply the meal voucher benefit.
    SCPFrMealVoucherEnabledNever,
} NS_SWIFT_NAME(FrMealVoucherEnabled);

/**
 French meal voucher benefit details for a PaymentIntent.

 @see https://docs.stripe.com/api/payment_intents/create#create_payment_intent-payment_details-benefit-fr_meal_voucher
 */
NS_SWIFT_NAME(FrMealVoucherParameters)
@interface SCPFrMealVoucherParameters : NSObject <NSCopying>

/**
 `SCPFrMealVoucherEnabled` as a nullable NSNumber. When nil, the parameter is not sent.
 */
@property (nonatomic, strong, nullable, readonly) NSNumber *enabled;

/**
 Use `SCPFrMealVoucherParametersBuilder`
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 Use `SCPFrMealVoucherParametersBuilder`
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder class for `SCPFrMealVoucherParameters`.
 */
NS_SWIFT_NAME(FrMealVoucherParametersBuilder)
@interface SCPFrMealVoucherParametersBuilder : SCPBuilder <SCPFrMealVoucherParameters *>

/// @see `SCPFrMealVoucherParameters.enabled`
- (SCPFrMealVoucherParametersBuilder *)setEnabled:(SCPFrMealVoucherEnabled)enabled;

@end

/**
 Benefit details for a PaymentIntent.

 @see https://docs.stripe.com/api/payment_intents/create#create_payment_intent-payment_details-benefit
 */
NS_SWIFT_NAME(BenefitParameters)
@interface SCPBenefitParameters : NSObject <NSCopying>

/**
 French meal voucher benefit details.
 */
@property (nonatomic, strong, nullable, readonly) SCPFrMealVoucherParameters *frMealVoucher;

/**
 Use `SCPBenefitParametersBuilder`
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 Use `SCPBenefitParametersBuilder`
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder class for `SCPBenefitParameters`.
 */
NS_SWIFT_NAME(BenefitParametersBuilder)
@interface SCPBenefitParametersBuilder : SCPBuilder <SCPBenefitParameters *>

/// @see `SCPBenefitParameters.frMealVoucher`
- (SCPBenefitParametersBuilder *)setFrMealVoucher:(nullable SCPFrMealVoucherParameters *)frMealVoucher;

@end

/**
 Payment details for a PaymentIntent.

 @see https://docs.stripe.com/api/payment_intents/create#create_payment_intent-payment_details
 */
NS_SWIFT_NAME(PaymentDetailsParameters)
@interface SCPPaymentDetailsParameters : NSObject <NSCopying>

/** Details for a money services transaction. */
@property (nonatomic, nullable, strong, readonly) SCPMoneyServicesParameters *moneyServices;

/**
 Benefit details for this PaymentIntent.
 */
@property (nonatomic, strong, nullable, readonly) SCPBenefitParameters *benefit;

/** An ordered list of Fleet data entries for this PaymentIntent. */
@property (nonatomic, copy, nullable, readonly) NSArray<SCPFleetDataParameters *> *fleetDataParametersList;

/**
 Use `SCPPaymentDetailsParametersBuilder`
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 Use `SCPPaymentDetailsParametersBuilder`
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder class for `SCPPaymentDetailsParameters`.
 */
NS_SWIFT_NAME(PaymentDetailsParametersBuilder)
@interface SCPPaymentDetailsParametersBuilder : SCPBuilder <SCPPaymentDetailsParameters *>

/**
 Sets details for a money-services transaction.

 @param moneyServices Money-services details, or nil to leave them unspecified.
 */
- (SCPPaymentDetailsParametersBuilder *)setMoneyServices:(nullable SCPMoneyServicesParameters *)moneyServices;

/// @see `SCPPaymentDetailsParameters.benefit`
- (SCPPaymentDetailsParametersBuilder *)setBenefit:(nullable SCPBenefitParameters *)benefit;

/** Sets the Fleet data entries for this PaymentIntent, preserving their order. */
- (SCPPaymentDetailsParametersBuilder *)setFleetDataParametersList:(nullable NSArray<SCPFleetDataParameters *> *)fleetDataParametersList;

@end

NS_ASSUME_NONNULL_END
