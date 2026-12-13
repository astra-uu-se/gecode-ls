#include "highs-asset.hh"


#include <cstdint>
#include <limits>
#include <stdexcept>

HighsAsset::HighsAsset(SearchController &searchController, FlatZincSpace &fg, const FlatZincOptionsStruct &fopt, unsigned int assetId, unsigned int numThreads)
    : BaseAsset(fg, fg.deepClone(), fopt, assetId, AssetType::SYSTEMATIC_SEARCH),
      _searchController(searchController), _numThreads(numThreads),
      executor(new HighsAssetExecutor(*this, searchController))
{
    // TODO: Move these to executor?
    if (static_cast<std::uintmax_t>(numThreads) >
        static_cast<std::uintmax_t>(std::numeric_limits<HighsInt>::max())) {
        throw std::invalid_argument("HiGHS thread count is too large");
    }
    
    // Disable logging from HiGHS
    if (_highs.setOptionValue("output_flag", false) != HighsStatus::kOk) {
        throw std::runtime_error("Failed to disable HiGHS output");
    }
    
    // TODO: Need to reset the runner before setting the thread count?
    if (_highs.setOptionValue("threads", static_cast<HighsInt>(numThreads)) != HighsStatus::kOk) {
        throw std::runtime_error("Failed to set HiGHS thread count");
    }
}

HighsAssetExecutor::HighsAssetExecutor(HighsAsset& asset, SearchController& controller)
    : _asset(asset), _controller(controller)
{
}

void HighsAssetExecutor::run() {
}