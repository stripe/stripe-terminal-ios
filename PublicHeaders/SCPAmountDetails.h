//
// SCPAmountDetails.h
// StripeTerminal
//
// Created by Brian Cooke on 11/9/22.
// Copyright (c) 2022 Stripe. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class SCPTip, SCPSurchargeDetails, SCPLineItemList, SCPAmountDetailsError;

/**
 Contains details about items included in the [PaymentIntent] amount
 */
NS_SWIFT_NAME(AmountDetails)
@interface SCPAmountDetails : NSObject <NSCopying>

/// Details about the tip
@property (nonatomic, nullable, readonly) SCPTip *tip;

/// Details about the surcharge
@property (nonatomic, nullable, readonly) SCPSurchargeDetails *surcharge;

/**
 The expanded page of products included in this payment.
 */
@property (nonatomic, nullable, readonly) SCPLineItemList *lineItems;

/**
 Arithmetic validation errors returned when enforcement is disabled.
 */
@property (nonatomic, nullable, readonly) SCPAmountDetailsError *error;

/**
 You cannot directly instantiate `SCPAmountDetails`.
 */
- (instancetype)init NS_UNAVAILABLE;

/**
 You cannot directly instantiate `SCPAmountDetails`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
