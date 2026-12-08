//
//  StartPaymentViewController.swift
//  Example
//
//  Created by Ben Guo on 9/6/18.
//  Copyright © 2018 Stripe. All rights reserved.
//

import Static
import StripeTerminal
import UIKit

class StartPaymentViewController: TableViewController, CancelingViewController {

    private var useExistingPaymentIntent = false
    private let paymentIntentClientSecretView = TextFieldView(placeholderText: "pi_…_secret_…")
    private let amountView = AmountInputView()
    private let currencyView = CurrencyInputView()
    private var startSection: Section?
    private var skipTipping = false
    private var skipDonation = false
    private var collectSurchargeConsent = false
    private var enableCustomerCancellation = true
    private var interacPresentEnabled = false
    private var includeLineItems = false
    #if SCP_INTERNAL_TEST_APP
    private var includeFleetAndEvChargingSampleData = false
    private var lineItemConfiguration: [EditableLineItem]?
    #endif
    private var enforceArithmeticValidation: Bool?
    private var captureMethod = CaptureMethod.automaticAsync
    private var refundAfterPayment = false
    private let linkedRefundAmountView = TextFieldView(
        placeholderText: "Full remaining amount",
        keyboardType: .numberPad
    )
    private let linkedRefundMetadataKeyView = TextFieldView(placeholderText: "Metadata key")
    private let linkedRefundMetadataValueView = TextFieldView(placeholderText: "Metadata value")
    private let linkedRefundInstructionsEmailView = TextFieldView(
        placeholderText: "Refund instructions email",
        keyboardType: .emailAddress
    )
    private lazy var linkedRefundMetadataFields: UIStackView = {
        let stackView = UIStackView(
            arrangedSubviews: [linkedRefundMetadataKeyView, linkedRefundMetadataValueView]
        )
        stackView.axis = .vertical
        return stackView
    }()
    private var linkedRefundReason: String?
    private var linkedRefundReverseTransfer: Bool?
    private var linkedRefundApplicationFee: Bool?
    private var requiresManualCapture: Bool {
        requestExtendedAuthorization || requestIncrementalAuthorizationSupport
    }
    private var effectiveCaptureMethod: CaptureMethod {
        requiresManualCapture ? .manual : captureMethod
    }
    private var manualPreferredEnabled = false
    private var setupFutureUsage: String?
    private var requestedPriority: String?
    private var requestExtendedAuthorization = false
    private var requestInstallments = false
    private var frMealVoucherEnabled = false
    private var requestIncrementalAuthorizationSupport = false
    private var requestPartialAuthorization: String?
    private var requestMulticapture: String?
    private var requestReauthorization: CardPresentRequestReauthorization?
    private var declineCardBrand: String?
    private var recollectAfterCardBrandDecline = false
    private let isSposReader: Bool
    private var updatePaymentIntent = false
    private var requestDcc = false
    private var skipCapture = false
    private var paymentMethodTypes: [PaymentMethodType] = [
        .cardPresent,
        .card,
        .interacPresent,
        .wechatPay,
        .affirm,
        .paynow,
        .paypay,
        .klarna,
        .swish,
        .alipayPlus,
    ]
    private var selectedPaymentMethodTypes: [PaymentMethodType] = [.cardPresent]
    private var allowRedisplay: AllowRedisplay = AllowRedisplay.always
    private var moto = false
    private var skipCvc = false
    private var useProcessPaymentIntent = false

    private var connectedAccountId: String {
        connectedAccountTextField.textField.text ?? ""
    }

    private var applicationFeeAmount: NSNumber {
        NSNumber(value: (Double(applicationFeeAmountTextField.textField.text ?? "0") ?? 0))
    }

    private let connectedAccountTextField = TextFieldView(
        placeholderText: "Connected Stripe Account ID"
    )

    private let applicationFeeAmountTextField = TextFieldView(placeholderText: "Application Fee Amount")

    private var offlineBehavior: OfflineBehavior = .preferOnline

    private var effectiveOfflineBehavior: OfflineBehavior {
        refundAfterPayment ? .requireOnline : offlineBehavior
    }

    private var effectiveSkipCapture: Bool {
        refundAfterPayment ? false : skipCapture
    }

    private var onReceiptTip: UInt = 0

    private lazy var offlineTransactionLimitTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "10000", keyboardType: .numberPad)
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        return textField
    }()

    private lazy var offlineStoredTransactionLimitTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "50000", keyboardType: .numberPad)
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        return textField
    }()

    private lazy var tipFields: UIStackView = {
        let textFields = UIStackView()
        textFields.axis = .vertical
        textFields.addArrangedSubview(tipEligibleAmountTextField)
        textFields.addArrangedSubview(postAuthTipAmountTextField)
        return textFields
    }()

    private lazy var tipEligibleAmountTextField: AmountInputView = {
        let textField = AmountInputView(
            footer: "Must have on-reader tipping configured to have any effect.",
            placeholderText: "Tip-eligible amount"
        )
        textField.textField.text = nil
        textField.textField.clearButtonMode = .whileEditing
        textField.textField.keyboardType = .numbersAndPunctuation
        return textField
    }()

    private lazy var postAuthTipAmountTextField: AmountInputView = {
        let textField = AmountInputView(
            footer: "overcapture_supported must be true for the capture to succeed.",
            placeholderText: "Post-auth tip amount (overcapture)"
        )
        textField.textField.text = nil
        textField.textField.clearButtonMode = .whileEditing
        textField.textField.keyboardType = .numbersAndPunctuation
        return textField
    }()

    private lazy var simulatedTipAmountTextField: AmountInputView = {
        let textField = AmountInputView(placeholderText: "Simulated tip amount", keyboardType: .numberPad)
        textField.textField.text = nil
        textField.textField.clearButtonMode = .whileEditing
        return textField
    }()

    private lazy var surchargeNoticeTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "Surcharge Notice")
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        textField.textField.keyboardType = .default
        return textField
    }()

    private lazy var surchargeConsentTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "Surcharge Consent Notice")
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        textField.textField.keyboardType = .default
        return textField
    }()

    private lazy var amountSurchargeTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "Amount Surcharge", keyboardType: .numberPad)
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        return textField
    }()

    private lazy var returnUrlTextField: TextFieldView = {
        let textField = TextFieldView(placeholderText: "Return URL", keyboardType: .URL)
        textField.textField.text = "https://stripe.com/"  // Default return URL for redirect payment methods
        textField.textField.autocorrectionType = .no
        textField.textField.autocapitalizationType = .none
        textField.textField.clearButtonMode = .whileEditing
        return textField
    }()

    init(isSposReader: Bool) {
        self.isSposReader = isSposReader
        super.init(style: .grouped)
    }

    required init?(coder aDecoder: NSCoder) {
        fatalError("init(coder:) has not been implemented")
    }

    override func viewDidLoad() {
        super.viewDidLoad()
        self.addKeyboardDisplayObservers()

        self.navigationItem.rightBarButtonItem = UIBarButtonItem(
            title: "Collect",
            style: .plain,
            target: self,
            action: #selector(startPayment)
        )

        title = "Collect card payment"

        paymentIntentClientSecretView.textField.autocorrectionType = .no
        paymentIntentClientSecretView.textField.autocapitalizationType = .none
        paymentIntentClientSecretView.textField.clearButtonMode = .whileEditing
        paymentIntentClientSecretView.textField.delegate = self

        connectedAccountTextField.textField.autocorrectionType = .no
        connectedAccountTextField.textField.autocapitalizationType = .none
        connectedAccountTextField.textField.delegate = self
        connectedAccountTextField.textField.clearButtonMode = .whileEditing

        applicationFeeAmountTextField.textField.autocorrectionType = .no
        applicationFeeAmountTextField.textField.autocapitalizationType = .none
        applicationFeeAmountTextField.textField.delegate = self
        applicationFeeAmountTextField.textField.clearButtonMode = .whileEditing
        applicationFeeAmountTextField.textField.keyboardType = .numberPad

        offlineTransactionLimitTextField.textField.delegate = self
        offlineStoredTransactionLimitTextField.textField.delegate = self

        surchargeNoticeTextField.textField.delegate = self
        surchargeConsentTextField.textField.delegate = self
        amountSurchargeTextField.textField.delegate = self

        returnUrlTextField.textField.delegate = self

        [
            linkedRefundAmountView,
            linkedRefundMetadataKeyView,
            linkedRefundMetadataValueView,
            linkedRefundInstructionsEmailView,
        ].forEach { fieldView in
            fieldView.textField.autocorrectionType = .no
            fieldView.textField.autocapitalizationType = .none
            fieldView.textField.clearButtonMode = .whileEditing
            fieldView.textField.delegate = self
        }

        amountView.onAmountUpdated = { [unowned self] amountString in
            self.startSection?.header = Section.Extremity.title(amountString)
            self.updateContent()
        }

        currencyView.onCurrencyUpdated = { [unowned self] currencyString in
            self.amountView.numberFormatter.currencyCode = currencyString
            self.startSection?.header = Section.Extremity.title(self.amountView.amountString)
            self.updateContent()
        }

        currencyView.onCurrencyUpdated(currencyView.currency)

        let headerString: String
        if ReaderViewController.readerConfiguration.simulated {
            headerString = "Collect a card payment using a simulated reader."
        } else {
            let readerString: String = {
                if let reader = Terminal.shared.connectedReader {
                    return "the \(Terminal.stringFromDeviceType(reader.deviceType))"
                } else {
                    return "reader"
                }
            }()
            headerString = "Collect a card payment using a physical Stripe test card and \(readerString)"
        }
        self.startSection = Section(
            header: Section.Extremity.title(self.amountView.amountString),
            rows: [
                Row(
                    text: "Collect payment",
                    selection: { [unowned self] in
                        self.startPayment()
                    },
                    cellClass: ButtonCell.self
                )
            ],
            footer: Section.Extremity.title(headerString)
        )

        updateContent()
    }

    override func viewDidAppear(_ animated: Bool) {
        super.viewDidAppear(animated)
        // pop if things don't look right
        let message: String? = {
            if Terminal.shared.connectedReader == nil {
                return "No reader connected"
            } else if Terminal.shared.connectionStatus != .connected {
                return
                    "Terminal SDK is not in the connected state: \(Terminal.stringFromConnectionStatus(Terminal.shared.connectionStatus))"
            } else if Terminal.shared.paymentStatus != .ready {
                return
                    "Terminal SDK is not ready for payment: \(Terminal.stringFromPaymentStatus(Terminal.shared.paymentStatus))"
            } else {
                return nil
            }
        }()
        if let message {
            self.presentAlert(title: "Unexpected State", message: message) { [unowned self] _ in
                navigationController?.popViewController(animated: true)
            }
            return
        }
    }

    // MARK: - UIAdaptivePresentationControllerDelegate

    func presentationControllerDidDismiss(_ presentationController: UIPresentationController) {
        performCancel(presentationController: presentationController)
    }

    // MARK: - Internal

    @objc
    internal func startPayment() {
        do {
            let paymentIntentSource: PaymentIntentSource
            if useExistingPaymentIntent {
                let clientSecret =
                    paymentIntentClientSecretView.textField.text?
                    .trimmingCharacters(in: .whitespacesAndNewlines) ?? ""
                guard clientSecret.hasPrefix("pi_"), clientSecret.contains("_secret_") else {
                    self.presentAlert(
                        title: "Invalid PaymentIntent",
                        message: "Enter a PaymentIntent client secret (pi_…_secret_…), rather than its ID."
                    )
                    return
                }
                paymentIntentSource = .retrieve(clientSecret: clientSecret)
            } else {
                paymentIntentSource = .create(try createPaymentParamsBuilder().build())
            }
            let (collectConfig, confirmConfig) = try createConfigurations()
            let linkedRefundOptions = refundAfterPayment ? try makeLinkedRefundOptions() : nil

            let vc = PaymentViewController(
                paymentIntentSource: paymentIntentSource,
                collectConfig: collectConfig,
                confirmConfig: confirmConfig,
                declineCardBrand: declineCardBrand,
                recollectAfterCardBrandDecline: recollectAfterCardBrandDecline,
                isSposReader: self.isSposReader,
                offlineTransactionLimit: Int(offlineTransactionLimitTextField.textField.text ?? "10000") ?? 10000,
                offlineTotalTransactionLimit: Int(offlineStoredTransactionLimitTextField.textField.text ?? "50000")
                    ?? 50000,
                offlineBehavior: self.effectiveOfflineBehavior,
                skipCapture: self.effectiveSkipCapture,
                onReceiptTip: self.onReceiptTip,
                useProcessPaymentIntent: self.useProcessPaymentIntent,
                linkedRefundOptions: linkedRefundOptions
            )
            let navController = LargeTitleNavigationController(rootViewController: vc)
            navController.presentationController?.delegate = self
            self.present(navController, animated: true, completion: nil)
        } catch {
            // Validation error generating the config.
            self.presentAlert(error: error)
        }
    }

    private func createPaymentParamsBuilder() throws -> PaymentIntentParametersBuilder {
        let onReceiptTipRequested = (UInt(postAuthTipAmountTextField.textField.text ?? "0") ?? 0) > 0
        let effectiveCaptureMethod = onReceiptTipRequested ? CaptureMethod.manual : self.effectiveCaptureMethod

        let paymentParamsBuilder = PaymentIntentParametersBuilder(
            amount: amountView.amount,
            currency: currencyView.currency
        )
        .setPaymentMethodTypes(self.selectedPaymentMethodTypes)
        .setCaptureMethod(effectiveCaptureMethod)
        .setSetupFutureUsage(setupFutureUsage)
        .setPaymentMethodOptionsParameters(makePaymentMethodOptionsParameters())
        .setMetadata([PaymentIntent.offlineIdMetadataKey: UUID().uuidString])

        if includeLineItems {
            paymentParamsBuilder.setAmountDetailsParameters(try makeSampleAmountDetails())
        }

        // Set up destination payment
        if !connectedAccountId.isEmpty {
            paymentParamsBuilder.setTransferDataDestination(connectedAccountId)
            paymentParamsBuilder.setOnBehalfOf(connectedAccountId)
        }

        if applicationFeeAmount != 0 {
            paymentParamsBuilder.setApplicationFeeAmount(applicationFeeAmount)
        }

        if frMealVoucherEnabled {
            paymentParamsBuilder.setPaymentDetails(makePaymentDetailsParameters())
        }

        return paymentParamsBuilder
    }

    private func makeSampleAmountDetails() throws -> AmountDetailsParameters {
        #if SCP_INTERNAL_TEST_APP
        let editableLineItems =
            lineItemConfiguration
            ?? EditableLineItem.samples(
                amount: amountView.amount,
                includeFleetAndEvChargingData: includeFleetAndEvChargingSampleData
            )
        let items = try editableLineItems.map { try $0.makeParameters() }
        #else
        let options = try LineItemPaymentMethodOptionsParametersBuilder()
            .setCardParameters(LineItemCardParametersBuilder().setCommodityCode("300").build())
            .setCardPresentParameters(LineItemCardPresentParametersBuilder().setCommodityCode("300").build())
            .build()
        let firstItemAmount = amountView.amount / 2
        let itemAmounts = [firstItemAmount, amountView.amount - firstItemAmount]
        let items = try itemAmounts.enumerated().map { index, unitCost in
            try LineItemParametersBuilder(productName: "Sample item \(index + 1)", unitCost: unitCost, quantity: 1)
                .setProductCode("SAMPLE\(index + 1)")
                .setUnitOfMeasure("each")
                .setTotalTaxAmount(0)
                .setPaymentMethodOptionsParameters(options)
                .build()
        }
        #endif
        let builder = AmountDetailsParametersBuilder().addLineItems(items)
        if let enforceArithmeticValidation {
            builder.setEnforceArithmeticValidation(enforceArithmeticValidation)
        }
        return try builder.build()
    }

    #if SCP_INTERNAL_TEST_APP
    private func editLineItemData() {
        let lineItems =
            lineItemConfiguration
            ?? EditableLineItem.samples(
                amount: amountView.amount,
                includeFleetAndEvChargingData: includeFleetAndEvChargingSampleData
            )
        let editor = LineItemEditorViewController(lineItems: lineItems) { [weak self] updatedLineItems in
            self?.lineItemConfiguration = updatedLineItems
            self?.updateContent()
        }
        navigationController?.pushViewController(editor, animated: true)
    }
    #endif

    private func createConfigurations() throws -> (CollectPaymentIntentConfiguration, ConfirmPaymentIntentConfiguration)
    {
        Terminal.shared.simulatorConfiguration.simulatedTipAmount = NSNumber(value: simulatedTipAmountTextField.amount)

        let collectConfigBuilder = createCollectConfigBuilder()
        let confirmConfigBuilder = createConfirmConfigBuilder()

        try configureOptionalSettings(
            collectConfigBuilder: collectConfigBuilder,
            confirmConfigBuilder: confirmConfigBuilder
        )

        return (try collectConfigBuilder.build(), try confirmConfigBuilder.build())
    }

    private func createCollectConfigBuilder() -> CollectPaymentIntentConfigurationBuilder {
        let updatePaymentIntent = self.updatePaymentIntent || (self.declineCardBrand != nil)
        var surchargeNotice: String?
        if let text = surchargeNoticeTextField.textField.text, !text.isEmpty {
            surchargeNotice = text
        }

        return CollectPaymentIntentConfigurationBuilder()
            .setSkipTipping(self.skipTipping)
            .setUpdatePaymentIntent(updatePaymentIntent)
            .setCustomerCancellation(self.enableCustomerCancellation ? .enableIfAvailable : .disableIfAvailable)
            .setRequestDynamicCurrencyConversion(self.requestDcc)
            .setSurchargeNotice(surchargeNotice)
            .setAllowRedisplay(self.allowRedisplay)
            .setSkipDonation(self.skipDonation)
    }

    private func createConfirmConfigBuilder() -> ConfirmPaymentIntentConfigurationBuilder {
        let confirmConfigBuilder = ConfirmPaymentIntentConfigurationBuilder()

        if let returnUrl = returnUrlTextField.textField.text {
            confirmConfigBuilder.setReturnUrl(returnUrl)
        }

        if let parsedAmount = parsedSurchargeAmount(), parsedAmount > 0 {
            let surchargeConfigurationBuilder = SurchargeConfigurationBuilder()
            surchargeConfigurationBuilder.setAmount(parsedAmount)

            let surchargeConsentBuilder = SurchargeConsentBuilder()
                .setCollection(collectSurchargeConsent ? .enabled : .disabled)
            if let surchargeConsentNoticeText = surchargeConsentTextField.textField.text,
                !surchargeConsentNoticeText.isEmpty
            {
                surchargeConsentBuilder.setNotice(surchargeConsentNoticeText)
            }

            do {
                surchargeConfigurationBuilder.setConsent(try surchargeConsentBuilder.build())
                confirmConfigBuilder.setSurcharge(try surchargeConfigurationBuilder.build())
            } catch {
                // Validation error generating the config.
                self.presentAlert(error: error)
            }
        }

        return confirmConfigBuilder
    }

    private func parsedSurchargeAmount() -> UInt? {
        guard let amountSurcharge = amountSurchargeTextField.textField.text else {
            return nil
        }
        return UInt(amountSurcharge, radix: 10)
    }

    private func configureMotoSettings(for collectConfigBuilder: CollectPaymentIntentConfigurationBuilder) throws {
        if self.moto {
            collectConfigBuilder.setMotoConfiguration(
                try MotoConfigurationBuilder()
                    .setSkipCvc(self.skipCvc)
                    .build()
            )
        }
    }

    private func configureOptionalSettings(
        collectConfigBuilder: CollectPaymentIntentConfigurationBuilder,
        confirmConfigBuilder: ConfirmPaymentIntentConfigurationBuilder
    ) throws {
        if let eligibleAmount = Int(tipEligibleAmountTextField.textField.text ?? "none") {
            collectConfigBuilder.setTippingConfiguration(
                try TippingConfigurationBuilder()
                    .setEligibleAmount(eligibleAmount)
                    .build()
            )
        }
        try configureMotoSettings(for: collectConfigBuilder)
        onReceiptTip = useExistingPaymentIntent ? 0 : (UInt(postAuthTipAmountTextField.textField.text ?? "0") ?? 0)
    }

    private func makePaymentMethodOptionsParameters() -> PaymentMethodOptionsParameters {
        let cardPresentParamsBuilder = CardPresentParametersBuilder()
            .setRequestExtendedAuthorization(self.requestExtendedAuthorization)
            .setRequestIncrementalAuthorizationSupport(self.requestIncrementalAuthorizationSupport)

        if manualPreferredEnabled {
            cardPresentParamsBuilder.setCaptureMethod(CardPresentCaptureMethod.manualPreferred)
        }

        if requestedPriority == "Domestic" {
            cardPresentParamsBuilder.setRequestedPriority(CardPresentRouting.domestic)
        }

        if requestedPriority == "International" {
            cardPresentParamsBuilder.setRequestedPriority(CardPresentRouting.international)
        }

        if requestPartialAuthorization == "if_available" {
            cardPresentParamsBuilder.setRequestPartialAuthorization(CardPresentRequestPartialAuthorization.ifAvailable)
        }
        if requestPartialAuthorization == "never" {
            cardPresentParamsBuilder.setRequestPartialAuthorization(CardPresentRequestPartialAuthorization.never)
        }
        if requestMulticapture == "if_available" {
            cardPresentParamsBuilder.setRequestMulticapture(CardPresentRequestMulticapture.ifAvailable)
        }
        if requestMulticapture == "never" {
            cardPresentParamsBuilder.setRequestMulticapture(CardPresentRequestMulticapture.never)
        }
        if let requestReauthorization {
            cardPresentParamsBuilder.setRequestReauthorization(requestReauthorization)
        }

        do {
            if requestInstallments {
                cardPresentParamsBuilder.setInstallments(
                    try InstallmentsParametersBuilder().setEnabled(true).build()
                )
            }
            return try PaymentMethodOptionsParametersBuilder(
                cardPresentParameters: try cardPresentParamsBuilder.build()
            ).build()
        } catch {
            fatalError("Error building PaymentMethodOptionsParameters: \(error.localizedDescription)")
        }
    }

    private func makePaymentDetailsParameters() -> PaymentDetailsParameters {
        do {
            let frMealVoucher = try FrMealVoucherParametersBuilder().setEnabled(.ifPaymentMethodIsEligible).build()
            let benefit = try BenefitParametersBuilder().setFrMealVoucher(frMealVoucher).build()
            return try PaymentDetailsParametersBuilder().setBenefit(benefit).build()
        } catch {
            fatalError("Error building PaymentDetailsParameters: \(error.localizedDescription)")
        }
    }

    private func makeAmountSection() -> Section {
        Section(
            header: "AMOUNT",
            rows: [],
            footer: Section.Extremity.autoLayoutView(amountView)
        )
    }

    private func makeCurrencySection() -> Section {
        Section(
            header: "CURRENCY",
            rows: [],
            footer: Section.Extremity.autoLayoutView(currencyView)
        )
    }

    private func makeTippingSection() -> Section {
        // Existing PaymentIntents may use automatic capture, so a post-auth tip cannot be guaranteed.
        postAuthTipAmountTextField.isHidden = useExistingPaymentIntent

        return Section(
            header: "TIPPING",
            rows: [
                Row(
                    text: "Skip Tipping",
                    accessory: .switchToggle(value: self.skipTipping) { [unowned self] _ in
                        self.skipTipping.toggle()
                        self.updateContent()
                    }
                )
            ],
            footer: .autoLayoutView(tipFields)
        )
    }

    private func makeDonationSection() -> Section? {
        return Section(
            header: "DONATION",
            rows: [
                Row(
                    text: "Skip Donation",
                    accessory: .switchToggle(value: self.skipDonation) { [unowned self] _ in
                        self.skipDonation.toggle()
                        self.updateContent()
                    }
                )
            ],
        )
    }

    private func makeTransactionSection() -> Section? {
        if self.isSposReader {
            return Section(
                header: "TRANSACTION FEATURES",
                rows: [
                    Row(
                        text: "Customer cancellation",
                        accessory: .switchToggle(value: self.enableCustomerCancellation) { [unowned self] _ in
                            self.enableCustomerCancellation.toggle()
                            self.updateContent()
                        }
                    )
                ]
            )
        } else {
            return nil
        }
    }

    private func makeSimulatedTipAmountSection() -> Section? {
        if Terminal.shared.connectedReader?.simulated == true {
            return Section(
                header: "SIMULATED TIP AMOUNT",
                footer: .autoLayoutView(simulatedTipAmountTextField)
            )
        } else {
            return nil
        }
    }

    private func makePaymentMethodTypesSection() -> Section {
        let paymentMethodTypesSection = Section(
            header: Section.Extremity.title("Payment Methods"),
            rows: paymentMethodTypes.map({ (key: PaymentMethodType) in
                let label = Terminal.stringFromPaymentMethodType(key)
                return Row(
                    text: "Enable \(label)",
                    accessory: .switchToggle(
                        value: self.selectedPaymentMethodTypes.contains(key),
                        { [unowned self] _ in
                            if let index = selectedPaymentMethodTypes.firstIndex(of: key) {
                                selectedPaymentMethodTypes.remove(at: index)
                            } else {
                                selectedPaymentMethodTypes.append(key)
                            }
                            self.updateContent()
                        }
                    )
                )
            })
        )
        return paymentMethodTypesSection
    }

    private func makePaymentMethodSection() -> Section {
        // TERMINAL-34013: Simulated TTP reader has simulated set to false
        let shouldShowTestCardPickerView =
            Terminal.shared.connectedReader?.simulated == true
            || (Terminal.shared.connectedReader?.serialNumber == "TAPTOPAYSIMULATOR-1")

        let paymentMethodSection = Section(
            header: Section.Extremity.title("Payment Method Options"),
            rows: makeCreatePaymentIntentRows()
                + [
                    makeSkipCaptureRow(),
                    Row(
                        text: "Mail Order / Telephone Order",
                        accessory: .switchToggle(
                            value: self.moto,
                            { [unowned self] _ in
                                if self.moto && self.skipCvc {
                                    self.skipCvc.toggle()  // turn skip CVC off it moto is turned off
                                }
                                self.moto.toggle()
                                self.selectedPaymentMethodTypes.append(.card)
                                self.updateContent()
                            }
                        )
                    ),
                    self.moto
                        ? Row(
                            text: "Skip CVV for MO/TO",
                            accessory: .switchToggle(
                                value: self.skipCvc,
                                { [unowned self] _ in
                                    self.skipCvc.toggle()
                                    self.updateContent()
                                }
                            )
                        ) : nil,
                    Row(
                        text: "Use processPaymentIntent",
                        accessory: .switchToggle(value: self.useProcessPaymentIntent) { [unowned self] _ in
                            self.useProcessPaymentIntent.toggle()
                            self.updateContent()
                        }
                    ),
                ].compactMap { $0 },  // removes skip CVV for MO/TO if moto isn't selected
            footer: shouldShowTestCardPickerView ? Section.Extremity.autoLayoutView(TestCardPickerView()) : nil
        )

        return paymentMethodSection
    }

    private func makeLineItemsSection() -> Section {
        var rows = [
            Row(
                text: "Include sample line items",
                accessory: .switchToggle(value: includeLineItems) { [unowned self] _ in
                    self.includeLineItems.toggle()
                    self.updateContent()
                }
            )
        ]
        if includeLineItems {
            #if SCP_INTERNAL_TEST_APP
            rows.append(
                Row(
                    text: "Include sample Fleet and EV charging data",
                    accessory: .switchToggle(value: includeFleetAndEvChargingSampleData) { [unowned self] _ in
                        self.includeFleetAndEvChargingSampleData.toggle()
                        self.lineItemConfiguration = nil
                        self.updateContent()
                    }
                )
            )
            rows.append(
                Row(
                    text: "Edit line item data",
                    detailText: "Product, Fleet, and EV fields",
                    selection: { [unowned self] in
                        self.editLineItemData()
                    },
                    accessory: .disclosureIndicator,
                    cellClass: Value1Cell.self
                )
            )
            #endif
            rows.append(
                Row(
                    text: "Enforce arithmetic validation",
                    detailText: enforceArithmeticValidation.map { String($0) } ?? "Default",
                    selection: { [unowned self] in
                        self.presentValuePicker(options: ["Default", "true", "false"]) { picked in
                            guard let picked else { return }
                            self.enforceArithmeticValidation = Bool(picked)
                            self.updateContent()
                        }
                    },
                    accessory: .disclosureIndicator,
                    cellClass: Value1Cell.self
                )
            )
        }
        #if SCP_INTERNAL_TEST_APP
        let footerText = "Two editable sample products whose total matches the payment amount."
        #else
        let footerText = "Two sample products whose total matches the payment amount."
        #endif
        return Section(
            header: "Line items",
            rows: rows,
            footer: .title(footerText)
        )
    }

    private func makeCreatePaymentIntentRows() -> [Row] {
        guard !useExistingPaymentIntent else { return [] }

        return [
            makeCaptureMethodRow(),
            Row(
                text: "Enable Manual Preferred",
                accessory: .switchToggle(value: self.manualPreferredEnabled) { [unowned self] _ in
                    self.manualPreferredEnabled.toggle()
                    self.updateContent()
                }
            ),
            Row(
                text: "Requested Routing Priority",
                detailText: requestedPriority ?? "None",
                selection: { [unowned self] in
                    self.presentValuePicker(options: ["Domestic", "International", "None"]) { picked in
                        self.requestedPriority = (picked == "None") ? nil : picked
                        self.updateContent()
                    }
                },
                accessory: .disclosureIndicator,
                cellClass: Value1Cell.self
            ),
            Row(
                text: "Request Extended Authorization",
                accessory: .switchToggle(value: self.requestExtendedAuthorization) { [unowned self] _ in
                    let wasManualCaptureRequired = self.requiresManualCapture
                    self.requestExtendedAuthorization.toggle()
                    if !wasManualCaptureRequired && self.requiresManualCapture {
                        self.showManualCaptureToast()
                    }
                    self.updateContent()
                }
            ),
            Row(
                text: "Enable Installments",
                accessory: .switchToggle(value: self.requestInstallments) { [unowned self] _ in
                    self.requestInstallments.toggle()
                    self.updateContent()
                }
            ),
            Row(
                text: "Enable FR Meal Voucher",
                accessory: .switchToggle(value: self.frMealVoucherEnabled) { [unowned self] _ in
                    self.frMealVoucherEnabled.toggle()
                    self.updateContent()
                }
            ),
            Row(
                text: "Request Incremental Authorization Support",
                accessory: .switchToggle(value: self.requestIncrementalAuthorizationSupport) {
                    [unowned self] _ in
                    let wasManualCaptureRequired = self.requiresManualCapture
                    self.requestIncrementalAuthorizationSupport.toggle()
                    if !wasManualCaptureRequired && self.requiresManualCapture {
                        self.showManualCaptureToast()
                    }
                    self.updateContent()
                }
            ),
        ]
    }

    private func makeCaptureMethodRow() -> Row {
        if requiresManualCapture {
            return Row(
                text: "Capture Method",
                detailText: effectiveCaptureMethod.toString(),
                accessory: .none,
                cellClass: Value1Cell.self
            )
        }

        return Row(
            text: "Capture Method",
            detailText: effectiveCaptureMethod.toString(),
            selection: { [unowned self] in
                self.presentValuePicker(options: ["automatic_async", "automatic", "manual"]) { picked in
                    switch picked {
                    case "automatic_async": self.captureMethod = .automaticAsync
                    case "automatic": self.captureMethod = .automatic
                    case "manual": self.captureMethod = .manual
                    default: break
                    }
                    self.updateContent()
                }
            },
            accessory: .disclosureIndicator,
            cellClass: Value1Cell.self
        )
    }

    private func makeSkipCaptureRow() -> Row {
        if refundAfterPayment {
            return Row(
                text: "Skip Capture (if available)",
                detailText: "false (required)",
                cellClass: Value1Cell.self
            )
        }

        return Row(
            text: "Skip Capture (if available)",
            accessory: .switchToggle(value: self.skipCapture) { [unowned self] _ in
                self.skipCapture.toggle()
                self.updateContent()
            }
        )
    }

    private func showManualCaptureToast() {
        guard let rootViewController = UIApplication.shared.rootViewController as? RootViewController else { return }
        rootViewController.toastView(
            viewToToast: LabelOverlayView(
                labelText: "Manual capture is required for extended or incremental authorization."
            )
        )
    }

    // Makes the UPDATE PAYMENT INTENT section
    private func makeUpdatePaymentIntentSection() -> Section? {
        let switchRow: [Row] = [
            Row(
                text: "Update PaymentIntent",
                accessory: .switchToggle(value: self.updatePaymentIntent) { [unowned self] _ in
                    self.updatePaymentIntent.toggle()
                    self.updateContent()
                    self.declineCardBrand = nil
                    self.recollectAfterCardBrandDecline = false
                }
            )
        ]
        let contentRows: [Row] = [
            Row(
                text: "Decline Card Brand",
                detailText: {
                    if let brand = declineCardBrand {
                        return brand
                    } else {
                        return "None"
                    }
                }(),
                selection: { [unowned self] in
                    let brands = [
                        "visa",
                        "amex",
                        "mastercard",
                        "discover",
                        "jcb",
                        "diners",
                        "interac",
                        "unionpay",
                        "eftpos_au",
                    ]
                    self.presentValuePicker(options: ["None"] + brands) {
                        picked in
                        self.declineCardBrand = nil
                        for brand in brands where picked == brand {
                            self.declineCardBrand = brand
                            break
                        }
                        self.updateContent()
                    }
                },
                accessory: .disclosureIndicator,
                cellClass: Value1Cell.self
            ),
            Row(
                text: "Recollect After Card Brand Decline",
                accessory: .switchToggle(value: recollectAfterCardBrandDecline) { [unowned self] _ in
                    recollectAfterCardBrandDecline.toggle()
                    self.updateContent()
                }
            ),
        ]
        let rows = self.updatePaymentIntent ? (switchRow + contentRows) : switchRow

        return Section(header: "UPDATE PAYMENT INTENT", rows: rows)
    }

    /// Makes the "SETUP FUTURE USAGE" section.
    private func makeSetupFutureUsageSection() -> Section? {
        let sfuItems = ["default", "on_session", "off_session"]
        let sfuRows: [Row] = [
            Row(
                text: "Value",
                accessory: .persistentSegmentedControl(
                    items: sfuItems,
                    selectedIndex: sfuItems.firstIndex(of: self.setupFutureUsage ?? "") ?? 0
                ) { [unowned self] newIndex, _ in
                    switch newIndex {
                    case 0: self.setupFutureUsage = nil
                    case 1: self.setupFutureUsage = "on_session"
                    case 2: self.setupFutureUsage = "off_session"
                    default:
                        fatalError("Unknown option selected")
                    }
                    updateContent()
                }
            )
        ]
        let allowRedisplayOptions = [AllowRedisplay.always, AllowRedisplay.limited, AllowRedisplay.unspecified]
        let allowRedisplayItems = ["always", "limited", "unspecified"]
        let allowRedisplayRows: [Row] = [
            Row(
                text: "Allow Redisplay",
                accessory: .persistentSegmentedControl(
                    items: allowRedisplayItems,
                    selectedIndex: allowRedisplayOptions.firstIndex(of: self.allowRedisplay) ?? 0
                ) { [unowned self] newIndex, _ in
                    self.allowRedisplay = allowRedisplayOptions[newIndex]
                    updateContent()
                }
            )
        ]
        return Section(
            header: "SETUP FUTURE USAGE",
            rows: self.setupFutureUsage?.isEmpty == false ? (sfuRows + allowRedisplayRows) : sfuRows
        )
    }

    func makeDestinationPaymentSection() -> Section {

        let destinationPaymentSection = Section(
            header: "Destination Charge",
            rows: [],
            footer: Section.Extremity.autoLayoutView(connectedAccountTextField)
        )
        return destinationPaymentSection
    }

    // TODO: Consolidate this section with the Destination Charge Section
    func makeApplicationFeeAmountSection() -> Section {

        let applicationFeeAmountSection = Section(
            header: "Application Fee Amount",
            rows: [],
            footer: Section.Extremity.autoLayoutView(applicationFeeAmountTextField)
        )
        return applicationFeeAmountSection
    }

    private func makeOfflineTransactionLimitSection() -> Section {
        let offlineTransactionLimitSection = Section(
            header: .title("Offline Mode Transaction Limit"),
            rows: [],
            footer: .autoLayoutView(offlineTransactionLimitTextField)
        )
        return offlineTransactionLimitSection
    }

    private func makeOfflineStoredTransactionLimitSection() -> Section {
        let offlineStoredTransactionLimitSection = Section(
            header: .title("Offline Mode Stored Transaction Limit"),
            rows: [],
            footer: .autoLayoutView(offlineStoredTransactionLimitTextField)
        )
        return offlineStoredTransactionLimitSection
    }

    private func makeOfflineBehaviorSection() -> Section {
        if refundAfterPayment {
            return Section(
                header: "OFFLINE BEHAVIOR",
                rows: [
                    Row(
                        text: "Behavior",
                        detailText: "require online",
                        cellClass: Value1Cell.self
                    )
                ]
            )
        }

        let rows: [Row] = [
            Row(
                accessory: .persistentSegmentedControl(
                    items: ["prefer online", "require online", "force offline"],
                    selectedIndex: 0
                ) { [unowned self] newIndex, _ in
                    switch newIndex {
                    case 0: self.offlineBehavior = .preferOnline
                    case 1: self.offlineBehavior = .requireOnline
                    case 2: self.offlineBehavior = .forceOffline
                    default:
                        fatalError("Unknown option selected")
                    }
                }
            )
        ]

        return Section(header: "OFFLINE BEHAVIOR", rows: rows)
    }

    #if SCP_LINKED_REFUNDS_TESTING
    private func makeLinkedRefundSections() -> [Section] {
        let toggleSection = Section(
            header: "LINKED REFUND TESTING",
            rows: [
                Row(
                    text: "Refund after payment",
                    accessory: .switchToggle(value: self.refundAfterPayment) { [unowned self] _ in
                        self.refundAfterPayment.toggle()
                        if self.refundAfterPayment {
                            self.skipCapture = false
                        }
                        self.updateContent()
                    }
                )
            ],
            footer: "Forces online processing, then issues a linked refund."
        )

        guard refundAfterPayment else {
            return [toggleSection]
        }

        return [
            toggleSection,
            Section(
                header: "REFUND AMOUNT",
                footer: .autoLayoutView(linkedRefundAmountView)
            ),
            Section(
                header: "REFUND REASON",
                rows: [
                    Row(
                        text: "Value",
                        detailText: linkedRefundReason ?? "default",
                        selection: { [unowned self] in
                            self.presentValuePicker(
                                options: ["default", "duplicate", "fraudulent", "requested_by_customer"]
                            ) { selectedReason in
                                self.linkedRefundReason = selectedReason == "default" ? nil : selectedReason
                                self.updateContent()
                            }
                        },
                        accessory: .disclosureIndicator,
                        cellClass: Value1Cell.self
                    )
                ]
            ),
            Section(
                header: "REFUND METADATA",
                footer: .autoLayoutView(linkedRefundMetadataFields)
            ),
            makeLinkedRefundBooleanSection(
                title: "REVERSE TRANSFER",
                value: linkedRefundReverseTransfer,
                onChange: { [unowned self] in self.linkedRefundReverseTransfer = $0 }
            ),
            makeLinkedRefundBooleanSection(
                title: "REFUND APPLICATION FEE",
                value: linkedRefundApplicationFee,
                onChange: { [unowned self] in self.linkedRefundApplicationFee = $0 }
            ),
            Section(
                header: "REFUND INSTRUCTIONS EMAIL",
                footer: .autoLayoutView(linkedRefundInstructionsEmailView)
            ),
        ]
    }

    private func makeLinkedRefundBooleanSection(
        title: String,
        value: Bool?,
        onChange: @escaping (Bool?) -> Void
    ) -> Section {
        let selectedIndex: Int
        switch value {
        case nil: selectedIndex = 0
        case true: selectedIndex = 1
        case false: selectedIndex = 2
        }

        return Section(
            header: Section.Extremity.title(title),
            rows: [
                Row(
                    text: "Value",
                    accessory: .persistentSegmentedControl(
                        items: ["default", "true", "false"],
                        selectedIndex: selectedIndex
                    ) { [unowned self] newIndex, _ in
                        switch newIndex {
                        case 0: onChange(nil)
                        case 1: onChange(true)
                        case 2: onChange(false)
                        default: fatalError("Unknown option selected")
                        }
                        self.updateContent()
                    }
                )
            ]
        )
    }
    #endif

    private func makeLinkedRefundOptions() throws -> LinkedRefundOptions {
        let amountText = trimmedText(from: linkedRefundAmountView)
        let amount: UInt?
        if amountText.isEmpty {
            amount = nil
        } else if let parsedAmount = UInt(amountText), parsedAmount > 0 {
            amount = parsedAmount
        } else {
            throw linkedRefundValidationError(
                "Refund amount must be a positive integer in the currency's smallest unit."
            )
        }

        let metadataKey = trimmedText(from: linkedRefundMetadataKeyView)
        let metadataValue = trimmedText(from: linkedRefundMetadataValueView)
        let metadata: [String: String]?
        if metadataKey.isEmpty && metadataValue.isEmpty {
            metadata = nil
        } else if !metadataKey.isEmpty && !metadataValue.isEmpty {
            metadata = [metadataKey: metadataValue]
        } else {
            throw linkedRefundValidationError(
                "Enter both a refund metadata key and value, or leave both blank."
            )
        }

        let instructionsEmail = trimmedText(from: linkedRefundInstructionsEmailView)
        return LinkedRefundOptions(
            amount: amount,
            reason: linkedRefundReason.map { refundReason(from: $0) },
            metadata: metadata,
            reverseTransfer: linkedRefundReverseTransfer,
            refundApplicationFee: linkedRefundApplicationFee,
            instructionsEmail: instructionsEmail.isEmpty ? nil : instructionsEmail
        )
    }

    private func refundReason(from value: String) -> RefundReason {
        switch value {
        case "duplicate": return .duplicate
        case "fraudulent": return .fraudulent
        case "requested_by_customer": return .requestedByCustomer
        default: fatalError("Unknown refund reason")
        }
    }

    private func trimmedText(from view: TextFieldView) -> String {
        view.textField.text?.trimmingCharacters(in: .whitespacesAndNewlines) ?? ""
    }

    private func linkedRefundValidationError(_ message: String) -> NSError {
        NSError(
            domain: "com.stripe-terminal-ios.example",
            code: 1002,
            userInfo: [NSLocalizedDescriptionKey: message]
        )
    }

    private func makeRequestPartialAuthorizationSection() -> Section {
        let rows: [Row] = [
            Row(
                accessory: .persistentSegmentedControl(
                    items: ["default", "if_available", "never"],
                    selectedIndex: 0
                ) { [unowned self] newIndex, _ in
                    switch newIndex {
                    case 0: self.requestPartialAuthorization = nil
                    case 1: self.requestPartialAuthorization = "if_available"
                    case 2: self.requestPartialAuthorization = "never"
                    default:
                        fatalError("Unknown option selected")
                    }
                }
            )
        ]

        return Section(header: "Partial Authorization", rows: rows)
    }

    private func makeRequestMulticaptureSection() -> Section {
        let rows: [Row] = [
            Row(
                accessory: .persistentSegmentedControl(
                    items: ["default", "if_available", "never"],
                    selectedIndex: 0
                ) { [unowned self] newIndex, _ in
                    switch newIndex {
                    case 0: self.requestMulticapture = nil
                    case 1: self.requestMulticapture = "if_available"
                    case 2: self.requestMulticapture = "never"
                    default:
                        fatalError("Unknown option selected")
                    }
                }
            )
        ]

        return Section(header: "Request Multicapture", rows: rows)
    }

    private func makeRequestReauthorizationSection() -> Section {
        let rows: [Row] = [
            Row(
                accessory: .persistentSegmentedControl(
                    items: ["default", "if_available", "never"],
                    selectedIndex: 0
                ) { [unowned self] newIndex, _ in
                    switch newIndex {
                    case 0: self.requestReauthorization = nil
                    case 1: self.requestReauthorization = CardPresentRequestReauthorization.ifAvailable
                    case 2: self.requestReauthorization = CardPresentRequestReauthorization.never
                    default:
                        fatalError("Unknown option selected")
                    }
                }
            )
        ]

        return Section(header: "Request Reauthorization", rows: rows)
    }

    /// Makes the "DCC" section.
    private func makeRequestDccSection() -> Section {
        let rows: [Row] = [
            Row(
                text: "Dynamic Currency Conversion",
                accessory: .switchToggle(value: self.requestDcc) { [unowned self] _ in
                    if !updatePaymentIntent {
                        self.updatePaymentIntent.toggle()
                    }
                    self.requestDcc.toggle()
                    self.updateContent()
                }
            )
        ]
        return Section(header: "Request Dynamic Currency Conversion", rows: rows)
    }

    private func makeSurchargeConsentSection() -> Section {
        Section(
            header: "Surcharge Consent",
            rows: [
                Row(
                    text: "Enable Surcharge Consent",
                    accessory: .switchToggle(value: self.collectSurchargeConsent) { [unowned self] _ in
                        self.collectSurchargeConsent.toggle()
                        if !self.updatePaymentIntent {
                            self.updatePaymentIntent.toggle()
                        }
                        self.updateContent()
                    }
                )
            ],
            footer: .autoLayoutView(surchargeConsentTextField)
        )
    }

    /// Makes the "Surcharge notice" section.
    private func makeSurchargeNoticeSection() -> Section {
        let surchargeNoticeSection = Section(
            header: .title("Surcharge Notice"),
            rows: [],
            footer: .autoLayoutView(surchargeNoticeTextField)
        )
        return surchargeNoticeSection
    }

    /// Makes the "Amount Surcharge" section.
    private func makeAmountSurchargeSection() -> Section {
        let amountSurchargeSection = Section(
            header: .title("Amount Surcharge"),
            rows: [],
            footer: .autoLayoutView(amountSurchargeTextField)
        )
        return amountSurchargeSection
    }

    /// Makes the "Return URL" section.
    private func makeReturnUrlSection() -> Section {
        let returnUrlSection = Section(
            header: .title("Return URL"),
            rows: [],
            footer: .autoLayoutView(returnUrlTextField)
        )
        return returnUrlSection
    }

    private func makePaymentIntentSourceSection() -> Section {
        Section(
            header: "PAYMENTINTENT",
            rows: [
                Row(
                    text: "Use existing PaymentIntent",
                    accessory: .switchToggle(value: useExistingPaymentIntent) { [unowned self] _ in
                        self.useExistingPaymentIntent.toggle()
                        self.updateContent()
                    }
                )
            ],
            footer: "Provide a client secret to retrieve an existing PaymentIntent. Creation settings are ignored."
        )
    }

    private func updateContent() {

        self.startSection?.header = Section.Extremity.title(
            useExistingPaymentIntent ? "Existing PaymentIntent" : amountView.amountString
        )
        var sections: [Section?] = [
            self.makePaymentIntentSourceSection(),
            useExistingPaymentIntent
                ? Section(
                    header: "CLIENT SECRET",
                    rows: [],
                    footer: Section.Extremity.autoLayoutView(paymentIntentClientSecretView)
                ) : nil,
            useExistingPaymentIntent ? nil : self.makeAmountSection(),
            useExistingPaymentIntent ? nil : self.makeCurrencySection(),
            self.makeTippingSection(),
            self.makeDonationSection(),
            self.makeTransactionSection(),
            self.makeSimulatedTipAmountSection(),
            useExistingPaymentIntent ? nil : self.makePaymentMethodTypesSection(),
            self.makePaymentMethodSection(),
            useExistingPaymentIntent ? nil : self.makeLineItemsSection(),
            useExistingPaymentIntent ? nil : self.makeRequestPartialAuthorizationSection(),
            useExistingPaymentIntent ? nil : self.makeRequestMulticaptureSection(),
            useExistingPaymentIntent ? nil : self.makeRequestReauthorizationSection(),
            self.makeRequestDccSection(),
            self.makeSurchargeNoticeSection(),
            self.makeAmountSurchargeSection(),
            self.makeSurchargeConsentSection(),
            self.makeUpdatePaymentIntentSection(),
            useExistingPaymentIntent ? nil : self.makeDestinationPaymentSection(),
            useExistingPaymentIntent ? nil : self.makeApplicationFeeAmountSection(),
            useExistingPaymentIntent ? nil : self.makeOfflineTransactionLimitSection(),
            useExistingPaymentIntent ? nil : self.makeOfflineStoredTransactionLimitSection(),
            useExistingPaymentIntent ? nil : self.makeOfflineBehaviorSection(),
            useExistingPaymentIntent ? nil : self.makeSetupFutureUsageSection(),
            self.makeReturnUrlSection(),
        ]

        #if SCP_LINKED_REFUNDS_TESTING
        sections.append(contentsOf: self.makeLinkedRefundSections())
        #endif

        sections.append(self.startSection)

        dataSource.sections = sections.compactMap { $0 }
    }
}

extension StartPaymentViewController: UITextFieldDelegate {
    func textFieldShouldReturn(_ textField: UITextField) -> Bool {
        textField.resignFirstResponder()
        return true
    }
}

// MARK: - PaymentIntent Metadata Helpers
extension PaymentIntent {
    public static let offlineIdMetadataKey = "offlineId"

    public var offlineId: String? {
        return metadata?[PaymentIntent.offlineIdMetadataKey]
    }
}
