//
//  RefundViewController.swift
//  Example
//
//  Created by James Little on 3/16/20.
//  Copyright © 2020 Stripe. All rights reserved.
//

import Static
import StripeTerminal
import UIKit

class RefundViewController: EventDisplayingViewController {
    private enum Mode {
        case process(ProcessRefundParameters, CollectRefundConfiguration)
        case confirm(ConfirmRefundParameters)
    }

    private let mode: Mode

    init(refundParams: ProcessRefundParameters, refundConfig: CollectRefundConfiguration) {
        self.mode = .process(refundParams, refundConfig)
        super.init()
        self.currentCancelLogMethod = .cancelCollectRefundPaymentMethod
    }

    init(refundParams: ConfirmRefundParameters) {
        self.mode = .confirm(refundParams)
        super.init()
    }

    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }

    override func viewDidLoad() {
        super.viewDidLoad()

        switch mode {
        case .process:
            // This sets the EventDisplayingVC's task which then will cancel the task when requested.
            task = Task {
                do {
                    defer {
                        self.task = nil
                        self.complete()
                    }

                    _ = try await processRefund()
                } catch {
                    // All error logging is handled in individual methods
                }
            }
        case .confirm:
            confirmRefund()
        }
    }

    private func processRefund() async throws -> Refund {
        var processEvent = LogEvent(method: .processRefund)
        self.events.append(processEvent)

        guard case .process(let refundParameters, let refundConfig) = mode else {
            fatalError("processRefund called for a linked refund")
        }

        do {
            let confirmedRefund = try await Terminal.shared.processRefund(
                refundParameters,
                collectConfig: refundConfig
            )

            self.handleRefundResult(confirmedRefund, event: &processEvent)
            return confirmedRefund
        } catch {
            self.handleRefundError(error, event: &processEvent)
            throw error
        }
    }

    private func confirmRefund() {
        guard case .confirm(let refundParameters) = mode else {
            fatalError("confirmRefund called for an in-person refund")
        }

        var confirmEvent = LogEvent(method: .confirmRefund)
        self.events.append(confirmEvent)

        Terminal.shared.confirmRefund(refundParameters) { [weak self] refund, error in
            guard let self else { return }

            defer {
                self.complete()
            }

            if let error {
                self.handleRefundError(error, event: &confirmEvent)
                self.handleAttachedRefund(error)
            } else if let refund {
                self.handleRefundResult(refund, event: &confirmEvent)
            } else {
                let error = NSError(
                    domain: "com.stripe-terminal-ios.example",
                    code: 1002,
                    userInfo: [NSLocalizedDescriptionKey: "confirmRefund completed without a Refund or an error."]
                )
                self.handleRefundError(error, event: &confirmEvent)
            }
        }
    }

    private func handleAttachedRefund(_ error: ConfirmRefundError) {
        guard let refund = error.refund else { return }

        var refundEvent = LogEvent(method: .confirmRefund)
        refundEvent.result = .errored
        refundEvent.object = .refund(refund)
        self.events.append(refundEvent)
    }

    private func handleRefundError(_ error: Error, event: inout LogEvent) {
        event.result = .errored
        event.object = .error(error as NSError)
        self.events.append(event)
        #if SCP_SHOWS_RECEIPTS
        if let error = error as? ConfirmRefundError,
            let refund = error.refund
        {
            self.events.append(ReceiptEvent(refund: refund))
        }
        #endif
    }

    private func handleRefundResult(_ refund: Refund, event: inout LogEvent) {
        event.object = .refund(refund)

        switch refund.status {
        case .succeeded:
            event.result = .succeeded
        case .pending:
            event.result = .message("Confirm Refund Pending")
        default:
            event.result = .errored
        }

        self.events.append(event)

        if refund.status == .succeeded {
            #if SCP_SHOWS_RECEIPTS
            self.events.append(ReceiptEvent(refund: refund))
            #endif
        }
    }
}
