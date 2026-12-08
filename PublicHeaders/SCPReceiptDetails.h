//
//  SCPReceiptDetails.h
//  StripeTerminal
//
//  Created by Ben Guo on 6/21/18.
//  Copyright © 2018 Stripe. All rights reserved.
//
//  Use of this SDK is subject to the Stripe Terminal Terms:
//  https://stripe.com/terminal/legal
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class SCPCardholderMessage;

/**
 Receipt details associated with a card present transaction.

 @see https://stripe.com/docs/api/charges/object#charge_object-payment_method_details-card_present-receipt
 */
NS_SWIFT_NAME(ReceiptDetails)
@interface SCPReceiptDetails : NSObject <NSCopying>

/**
 The type of account being debited or credited
 */
@property (nonatomic, nullable, readonly) NSString *accountType;

/**
 Also known as "Application Name". Required on EMV receipts.
 */
@property (nonatomic, readonly) NSString *applicationPreferredName;

/**
 Also known as "AID". Required on EMV receipts.
 */
@property (nonatomic, readonly) NSString *dedicatedFileName;

/**
 Identifier for this transaction
 */
@property (nonatomic, nullable, readonly) NSString *authorizationCode;

/**
 Authorization Response Code
 */
@property (nonatomic, readonly) NSString *authorizationResponseCode;

/**
 Application Cryptogram
 */
@property (nonatomic, readonly) NSString *applicationCryptogram;

/**
 TVR
 */
@property (nonatomic, readonly) NSString *terminalVerificationResults;

/**
 TSI
 */
@property (nonatomic, readonly) NSString *transactionStatusInformation;

/**
 CVM
 */
@property (nonatomic, readonly) NSString *cardholderVerificationMethod;

/**
 A message from the card issuer to show to the cardholder, and where it must be shown.
 */
@property (nonatomic, nullable, readonly) SCPCardholderMessage *cardholderMessage;

/**
 The transaction trace number sent to the network.
 */
@property (nonatomic, nullable, readonly) NSString *transactionTraceNumber;

/**
 The SIRET code or SIRET number allows the geographic identification of any French establishment or business.
 */
@property (nonatomic, nullable, readonly) NSString *siretNumber;

/**
 The bank code to print on the receipt.
 */
@property (nonatomic, nullable, readonly) NSString *bankCode;

/**
 The card acceptor identification code provided to the merchant.
 */
@property (nonatomic, nullable, readonly) NSString *acceptorIdentifier;

/**
 Acceptance system Terminal Application Identifier or Identifiant du système d'acceptation is a standard identifier for the terminal application used to process the transaction.
 */
@property (nonatomic, nullable, readonly) NSString *acceptanceSystemTerminalApplicationIdentifier;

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
