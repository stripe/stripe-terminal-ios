//
//  APIClient.swift
//  Stripe POS
//
//  Created by Ben Guo on 3/12/18.
//  Copyright © 2018 Stripe. All rights reserved.
//

import Foundation
import StripeTerminal

class APIClient: ConnectionTokenProvider {
    let baseURL: URL

    init(urlString: String) {
        guard let baseURL = URL(string: urlString) else {
            fatalError("Invalid URL: \(urlString)")
        }
        self.baseURL = baseURL
    }

    // MARK: ConnectionTokenProvider
    func fetchConnectionToken(_ completion: @escaping ConnectionTokenCompletionBlock) {
        let url = self.baseURL.appendingPathComponent("connection_token")

        URLSession.shared.stripeRequest(url: url, method: .post, parameters: nil) { result in
            switch result {
            case .success(let response):
                if let secret = response["secret"] as? String {
                    completion(secret, nil)
                } else {
                    completion(
                        nil,
                        NSError(
                            domain: "example",
                            code: 1,
                            userInfo: [NSLocalizedDescriptionKey: "Failed to decode connection token"]
                        )
                    )
                }
            case .failure(let error):
                if error.statusCode == 402 {
                    let description = error.errorMessage ?? "Failed to decode connection token"
                    completion(nil, error.nsError(domain: "example", code: 1, description: description))
                } else {
                    completion(nil, error.nsError(domain: "example"))
                }
            }
        }
    }

    // MARK: Endpoints for App

    /// Create PaymentIntent using https://github.com/stripe/example-terminal-backend
    ///
    /// - Parameters:
    ///   - params: parameters for PaymentIntent creation
    ///   - completion: called with result: either PaymentIntent client_secret, or the error
    func createPaymentIntent(
        _ params: PaymentIntentParameters,
        completion: @escaping (Swift.Result<String, Error>) -> Void
    ) {
        let url = self.baseURL.appendingPathComponent("create_payment_intent")

        var cardPresent: [String: Any] = [:]

        let requestExtendedAuth = params.paymentMethodOptionsParameters.cardPresentParameters
            .requestExtendedAuthorization
        if requestExtendedAuth {
            cardPresent["request_extended_authorization"] = String(requestExtendedAuth)
        }

        let requestIncrementalAuth = params.paymentMethodOptionsParameters.cardPresentParameters
            .requestIncrementalAuthorizationSupport
        if requestIncrementalAuth {
            cardPresent["request_incremental_authorization_support"] = String(requestIncrementalAuth)
        }

        if let installments = params.paymentMethodOptionsParameters.cardPresentParameters.installments {
            var installmentsParams: [String: Any] = [:]
            if let enabled = installments.enabled {
                installmentsParams["enabled"] = enabled.boolValue
            }
            cardPresent["installments"] = installmentsParams
        }

        let parameters: [String: Any] = [
            "amount": params.amount,
            "currency": params.currency,
            "capture_method": params.captureMethod.toString(),
            "description": params.statementDescriptor ?? "Example PaymentIntent",
            "payment_method_types": params.paymentMethodTypes.map { Terminal.stringFromPaymentMethodType($0) },
            "payment_method_options": [
                "card_present": cardPresent
            ],
        ]

        URLSession.shared.stripeRequest(url: url, method: .post, parameters: parameters) { result in
            switch result {
            case .success(let response):
                if let secret = response["secret"] as? String {
                    completion(.success(secret))
                    return
                }
                completion(
                    .failure(
                        NSError(
                            domain: "example",
                            code: 4,
                            userInfo: [NSLocalizedDescriptionKey: "Failed to create PaymentIntent"]
                        )
                    )
                )
            case .failure(let error):
                if error.statusCode == 402 {
                    let description = error.errorMessage ?? "Failed to create PaymentIntent"
                    completion(.failure(error.nsError(domain: "example", code: 4, description: description)))
                } else {
                    completion(.failure(error.nsError(domain: "example")))
                }
            }
        }
    }

    func capturePaymentIntent(
        _ paymentIntentId: String,
        stripeAccount: String? = nil,
        additionalParams: [String: Any]? = nil,
        completion: @escaping ErrorCompletionBlock
    ) {
        let url = self.baseURL.appendingPathComponent("capture_payment_intent")
        var params = additionalParams ?? [:]
        params["payment_intent_id"] = paymentIntentId

        URLSession.shared.stripeRequest(url: url, method: .post, parameters: params, parseJSON: false) { result in
            switch result {
            case .success:
                completion(nil)
            case .failure(let error):
                if error.statusCode == 402 {
                    completion(error.nsError(domain: "example", code: 2))
                } else {
                    completion(error.nsError(domain: "example"))
                }
            }
        }
    }

    func attachPaymentMethod(_ paymentMethodId: String, completion: @escaping ([String: AnyObject]?, Error?) -> Void) {
        let url = self.baseURL.appendingPathComponent("attach_payment_method_to_customer")

        URLSession.shared.stripeRequest(url: url, method: .post, parameters: ["payment_method_id": paymentMethodId]) {
            result in
            switch result {
            case .success(let response):
                completion(response.jsonObject, nil)
            case .failure(let error):
                if error.statusCode == 402 {
                    let description = error.errorMessage ?? "Failed to decode PaymentMethod & Customer"
                    completion(nil, error.nsError(domain: "example", code: 3, description: description))
                } else {
                    completion(nil, error.nsError(domain: "example"))
                }
            }
        }
    }

    func registerReader(
        withCode registrationCode: String,
        label: String,
        locationId: String,
        completion: @escaping ([String: AnyObject]?, Error?) -> Void
    ) {
        let url = self.baseURL.appendingPathComponent("register_reader")

        URLSession.shared.stripeRequest(
            url: url,
            method: .post,
            parameters: [
                "label": label,
                "registration_code": registrationCode,
                "location": locationId,
            ]
        ) { result in
            switch result {
            case .success(let response):
                completion(response.jsonObject, nil)
            case .failure(let error):
                if error.statusCode == 402 {
                    let description = error.errorMessage ?? "Failed to decode registered reader"
                    completion(nil, error.nsError(domain: "example", code: 3, description: description))
                } else {
                    completion(nil, error.nsError(domain: "example"))
                }
            }
        }
    }

    /**
    Creates a Location with the specified displayName and address
     */
    func createLocation(
        displayName: String,
        address: [String: String],
        completion: @escaping (LocationStub?, Error?) -> Void
    ) {
        let url = self.baseURL.appendingPathComponent("create_location")
        let parameters: [String: Any] = [
            "display_name": displayName,
            "address": address,
        ]

        URLSession.shared.stripeRequest(url: url, method: .post, parameters: parameters) { result in
            switch result {
            case .success(let response):
                if let stripeId = response["id"] as? String,
                    let displayName = response["display_name"] as? String
                {
                    let location = LocationStub(stripeId: stripeId, displayName: displayName)
                    completion(location, nil)
                } else {
                    completion(
                        nil,
                        NSError(
                            domain: "example",
                            code: 3,
                            userInfo: [NSLocalizedDescriptionKey: "Failed to decode created location"]
                        )
                    )
                }
            case .failure(let error):
                completion(nil, error.nsError(domain: "example"))
            }
        }
    }

}
