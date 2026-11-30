//
//  URLSession+StripeJSON.swift
//  Example
//
//  Created by Michal Adamczak on 8/28/26.
//  Copyright © 2026 Stripe. All rights reserved.
//

import Foundation

enum HTTPMethod: String {
    case get = "GET"
    case post = "POST"
    case put = "PUT"
    case delete = "DELETE"
}

struct HTTPResponse {
    let jsonObject: [String: AnyObject]?

    subscript(key: String) -> AnyObject? {
        return jsonObject?[key]
    }
}

enum StripeHTTPRequestError: LocalizedError {
    case networkError(Error)
    case nilDataResponse(statusCode: Int)
    case stripeAPIError(statusCode: Int, message: String)
    case unexpectedStatusCode(statusCode: Int, body: String?)
    case nonJSONBody(statusCode: Int, body: String)

    var errorDescription: String? {
        switch self {
        case .networkError(let error):
            return error.localizedDescription
        case .nilDataResponse:
            return "nil data response"
        case .stripeAPIError(_, let message):
            return message
        case .unexpectedStatusCode(let statusCode, _):
            return "Unexpected status code: \(statusCode)"
        case .nonJSONBody(_, let body):
            return body
        }
    }

    var statusCode: Int? {
        switch self {
        case .networkError:
            return nil
        case .nilDataResponse(let statusCode),
            .stripeAPIError(let statusCode, _),
            .unexpectedStatusCode(let statusCode, _),
            .nonJSONBody(let statusCode, _):
            return statusCode
        }
    }

    // Preserves legacy NSError code values from the original implementation
    var errorCode: Int {
        switch self {
        case .networkError:
            return 0
        case .nilDataResponse:
            return 10
        case .stripeAPIError:
            return 15
        case .unexpectedStatusCode:
            return 20
        case .nonJSONBody(let statusCode, _):
            return statusCode
        }
    }

    /// Error messages received from server. The example backend reports some failures (e.g. 402s) with
    /// a body that carries no Stripe error object, so the raw body is the only actionable diagnostic.
    var errorMessage: String? {
        switch self {
        case .stripeAPIError(_, let message):
            message
        case .nonJSONBody(_, let body):
            body
        case .unexpectedStatusCode(_, let body):
            body
        default:
            nil
        }
    }

    // Compatibility bridge: converts to NSError preserving legacy domain and code values
    func nsError(domain: String, code: Int? = nil, description: String? = nil) -> NSError {
        NSError(
            domain: domain,
            code: code ?? errorCode,
            userInfo: [NSLocalizedDescriptionKey: description ?? localizedDescription]
        )
    }
}

extension URLSession {
    /**
     Simple pre-evaluation code that simplifies call sites by looking for the stripe expected error in the JSON
     and logs the request id to the console and calls the completion with a Result object with JSON or error.

     Set parseJSON to false for endpoints that may return empty or non-JSON success responses.

     Completion is called on the main dispatch queue.
     */
    func stripeRequest(
        url: URL,
        method: HTTPMethod = .post,
        parameters: [String: Any]? = nil,
        headers: [String: String]? = nil,
        parseJSON: Bool = true,
        completion: @escaping (Result<HTTPResponse, StripeHTTPRequestError>) -> Void
    ) {
        let request = URLRequest(url: url, method: method, parameters: parameters, headers: headers)

        let task = dataTask(with: request) { data, response, error in
            let httpResponse = response as? HTTPURLResponse
            let statusCode = httpResponse?.statusCode ?? 0

            if let url = request.url {
                print(url.absoluteString)
            }
            if let requestId = httpResponse?.allHeaderFields["request-id"] as? String {
                print("Request-Id: \(requestId)")
            }

            DispatchQueue.main.async {
                if parseJSON {
                    completion(parseStripeResponse(statusCode: statusCode, data: data, error: error))
                } else {
                    completion(parseRawResponse(statusCode: statusCode, data: data, error: error))
                }
            }
        }
        task.resume()
    }
}

private func parseRawResponse(
    statusCode: Int,
    data: Data?,
    error: Error?
) -> Result<HTTPResponse, StripeHTTPRequestError> {
    if let error = error {
        return .failure(.networkError(error))
    }
    guard 200..<300 ~= statusCode else {
        let body =
            data.flatMap({ String(data: $0, encoding: .utf8) })
            ?? "Request failed with status \(statusCode)"
        return .failure(.nonJSONBody(statusCode: statusCode, body: body))
    }
    return .success(HTTPResponse(jsonObject: nil))
}

private func parseStripeResponse(
    statusCode: Int,
    data: Data?,
    error: Error?
) -> Result<HTTPResponse, StripeHTTPRequestError> {
    if let error = error {
        return .failure(.networkError(error))
    }
    guard let data = data else {
        return .failure(.nilDataResponse(statusCode: statusCode))
    }

    do {
        let json = try JSONSerialization.jsonObject(with: data) as? [String: AnyObject]
        // check for error from Stripe
        if let error = json?["error"] as? [String: AnyObject] {
            let message =
                error["message"] as? String
                ?? error["code"] as? String
                ?? error["type"] as? String
                ?? "Unknown Stripe error"
            return .failure(.stripeAPIError(statusCode: statusCode, message: message))
        }

        // Check for non-nil json and successful status code
        guard let json = json, 200..<300 ~= statusCode else {
            return .failure(
                .unexpectedStatusCode(statusCode: statusCode, body: String(data: data, encoding: .utf8))
            )
        }
        return .success(HTTPResponse(jsonObject: json))
    } catch {
        let body =
            String(data: data, encoding: .utf8)
            ?? "Request failed with status \(statusCode)"
        return .failure(.nonJSONBody(statusCode: statusCode, body: body))
    }
}

extension URLRequest {
    /**
     Stripe's v1 API only accepts form-encoded parameters, with nested values expressed in bracket
     notation (`a[b]=c`, `a[]=b`), matching Alamofire's `URLEncoding.default`. GET parameters are
     appended to the URL's query; other methods send them as the body.
     */
    fileprivate init(url: URL, method: HTTPMethod, parameters: [String: Any]? = nil, headers: [String: String]? = nil) {
        let query = parameters.flatMap { $0.isEmpty ? nil : $0.formURLEncodedQuery() }

        var requestURL = url
        if method == .get, let query {
            var components = URLComponents(url: url, resolvingAgainstBaseURL: false)
            let existingQuery = components?.percentEncodedQuery.map { $0 + "&" } ?? ""
            components?.percentEncodedQuery = existingQuery + query
            requestURL = components?.url ?? url
        }

        self.init(url: requestURL)
        httpMethod = method.rawValue
        headers?.forEach { setValue($1, forHTTPHeaderField: $0) }

        if method != .get, let query {
            if value(forHTTPHeaderField: "Content-Type") == nil {
                setValue("application/x-www-form-urlencoded; charset=utf-8", forHTTPHeaderField: "Content-Type")
            }
            httpBody = Data(query.utf8)
        }
    }
}

/// One flattened parameter, still in plain text: `name` is the fully bracketed path
/// (e.g. `payment_method_options[card_present][request_extended_authorization]`), `value` its scalar.
private typealias QueryParameter = (name: String, value: String)

extension [String: Any] {
    /// Renders these parameters as a form-urlencoded query string, sorted by name for stable output.
    fileprivate func formURLEncodedQuery() -> String {
        flattenedQueryParameters()
            .map { "\(percentEncodedQueryFragment($0.name))=\(percentEncodedQueryFragment($0.value))" }
            .joined(separator: "&")
    }

    /// Flattens nested containers into Stripe's bracket notation. `prefix` is the enclosing path, so
    /// a nested dictionary under `a` yields names like `a[b]`; nil at the top level.
    fileprivate func flattenedQueryParameters(prefix: String? = nil) -> [QueryParameter] {
        sorted { $0.key < $1.key }
            .flatMap { key, value in
                queryParameters(name: prefix.map { "\($0)[\(key)]" } ?? key, value: value)
            }
    }
}

/// Recurses into a single parameter value. Free function rather than an extension because the value
/// is `Any` — untyped, since callers build parameter dictionaries as heterogeneous literals.
private func queryParameters(name: String, value: Any) -> [QueryParameter] {
    switch value {
    case let dictionary as [String: Any]:
        dictionary.flattenedQueryParameters(prefix: name)
    case let array as [Any]:
        // Stripe expects repeated `name[]` entries rather than indices.
        array.flatMap { queryParameters(name: "\(name)[]", value: $0) }
    case let number as NSNumber:
        // Bools bridge to NSNumber, so check for them before falling back to number formatting.
        [(name, CFGetTypeID(number) == CFBooleanGetTypeID() ? (number.boolValue ? "1" : "0") : "\(number)")]
    case let bool as Bool:
        [(name, bool ? "1" : "0")]
    case is NSNull:
        [(name, "")]
    default:
        [(name, "\(value)")]
    }
}

/**
 Percent-encodes one query *name or value* — not a whole query string. `CharacterSet.urlQueryAllowed`
 describes what is legal in a complete query, so it permits the very delimiters we join fragments
 with; leaving `&` or `=` raw inside a value would let it forge extra parameters. Removing them here,
 before joining, is what keeps a value like `a=1&b=2` a single opaque value.

 The two removed sets are RFC 3986's gen-delims (minus `/?`, legal in a query) and sub-delims,
 matching Alamofire's `URLEncoding.escape` byte-for-byte. `#[]` are already absent from
 `urlQueryAllowed`; they are listed to keep the correspondence to the RFC sets legible.
 */
private func percentEncodedQueryFragment(_ fragment: String) -> String {
    var allowed = CharacterSet.urlQueryAllowed
    allowed.remove(charactersIn: ":#[]@" + "!$&'()*+,;=")
    // Only fails on malformed Unicode; an empty fragment is safer than one with unescaped delimiters.
    return fragment.addingPercentEncoding(withAllowedCharacters: allowed) ?? ""
}
