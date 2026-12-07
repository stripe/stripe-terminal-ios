//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>
#import <StripeTerminal/SCPBuilder.h>
#import <StripeTerminal/SCPLineItemParameters.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Industry-specific information about the amount in a `SCPPaymentIntent`. Use
 `SCPAmountDetailsParametersBuilder` to create an instance.
 */
NS_SWIFT_NAME(AmountDetailsParameters)
@interface SCPAmountDetailsParameters : NSObject <NSCopying>

/**
 Set to `false` to return arithmetic validation errors in the response without
 failing the request. Use this when the operation should proceed despite
 arithmetic errors in the line item data. Omit or set to `true` to return a
 400 error when validation fails. For card payments, line item data with
 arithmetic errors isn't sent to card networks.
 */
@property (nonatomic, copy, nullable, readonly) NSNumber *enforceArithmeticValidation;

/**
 A list of line items, each containing information about a product in the
 PaymentIntent. The API supports at most 200 line items.
 */
@property (nonatomic, copy, nullable, readonly) NSArray<SCPLineItemParameters *> *lineItemsParametersList;

/**
 Use `SCPAmountDetailsParametersBuilder`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 Use `SCPAmountDetailsParametersBuilder`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 Builder for `SCPAmountDetailsParameters`.
 */
NS_SWIFT_NAME(AmountDetailsParametersBuilder)
@interface SCPAmountDetailsParametersBuilder : SCPBuilder <SCPAmountDetailsParameters *>

/**
 Sets whether arithmetic errors reject the request.

 @see `SCPAmountDetailsParameters.enforceArithmeticValidation`
 */
- (instancetype)setEnforceArithmeticValidation:(BOOL)enforceArithmeticValidation;

/**
 Adds a product to the payment.
 */
- (instancetype)addLineItem:(SCPLineItemParameters *)lineItemParameters;

/**
 Adds products to the payment, preserving their order.
 */
- (instancetype)addLineItems:(NSArray<SCPLineItemParameters *> *)lineItemParametersList;

/**
 Builds the parameters using an immutable snapshot of the added products.
 */
- (SCPAmountDetailsParameters *)build:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
