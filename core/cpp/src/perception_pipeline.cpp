#include "jarvis/core/perception_pipeline.hpp"

#include <exception>
#include <utility>

namespace jarvis::core {

void PerceptionPipeline::add_provider(std::shared_ptr<const PerceptionProvider> provider) {
    if (provider) providers_.push_back(std::move(provider));
}

PerceptualRepresentation PerceptionPipeline::process(
    const PerceptionInput& input, const PerceptionContext& context) const {
    const PerceptionContext effective_context{
        input.sequence != 0 ? input.sequence : context.sequence,
        context.session_id,
        context.hints.empty() ? input.payload : context.hints};
    PerceptualRepresentation best;
    bool found = false;
    bool supported = false;
    bool provider_exception = false;
    bool invalid_provider_output = false;
    std::int64_t provider_failure_count = 0;

    // Providers are capabilities, not hardcoded cognition. Each capable provider
    // gets an opportunity to produce a representation; the strongest valid result
    // is selected. Provider failures are isolated and recorded in fallback metadata.
    for (const auto& provider : providers_) {
        if (!provider) continue;
        bool can_handle = false;
        try {
            can_handle = provider->supports(input);
        } catch (...) {
            provider_exception = true;
            ++provider_failure_count;
            continue;
        }
        if (!can_handle) continue;
        supported = true;

        try {
            auto candidate = provider->perceive(input, effective_context);
            if (candidate.sequence != effective_context.sequence || !validate(candidate)) {
                invalid_provider_output = true;
                ++provider_failure_count;
                continue;
            }
            if (!found || candidate.confidence > best.confidence) {
                best = std::move(candidate);
                found = true;
            }
        } catch (...) {
            provider_exception = true;
            ++provider_failure_count;
        }
    }

    if (found) {
        if (provider_failure_count != 0) {
            best.metadata.insert_or_assign("provider_failure_count", provider_failure_count);
        }
        return best;
    }

    Event event{effective_context.sequence, input.timestamp_ns, input.source, input.kind, input.payload};
    auto fallback = representation_.normalize(event);
    const std::string fallback_reason = providers_.empty()
        ? "no_registered_provider"
        : (!supported ? (provider_exception
                ? "provider_support_check_exception" : "no_supported_provider")
           : (provider_exception && invalid_provider_output
                ? "provider_exception_and_invalid_output"
                : (provider_exception ? "provider_exception"
                   : (invalid_provider_output ? "invalid_provider_output"
                                              : "no_usable_provider_output"))));
    fallback.metadata.insert_or_assign("perception_fallback_reason", fallback_reason);
    if (provider_failure_count != 0) {
        fallback.metadata.insert_or_assign("provider_failure_count", provider_failure_count);
    }
    return fallback;
}

bool PerceptionPipeline::validate(const PerceptualRepresentation& representation) const noexcept {
    return representation_.validate(representation);
}

std::size_t PerceptionPipeline::provider_count() const noexcept {
    return providers_.size();
}

} // namespace jarvis::core
