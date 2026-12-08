//
//  Copyright © 2026 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 An arithmetic validation error returned when enforcement is disabled.
 */
NS_SWIFT_NAME(AmountDetailsError)
@interface SCPAmountDetailsError : NSObject <NSCopying>

/**
 Code identifying the validation error.
 */
@property (nonatomic, copy, nullable, readonly) NSString *code;

/**
 Further details about the validation error.
 */
@property (nonatomic, copy, nullable, readonly) NSString *message;

/**
 You cannot directly instantiate `SCPAmountDetailsError`.
 */
- (instancetype)init NS_UNAVAILABLE;
/**
 You cannot directly instantiate `SCPAmountDetailsError`.
 */
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
