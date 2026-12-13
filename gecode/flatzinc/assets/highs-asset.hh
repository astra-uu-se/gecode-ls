#pragma once

#include <gecode/flatzinc/portfolio.hh>
#include <highs/Highs.h>

class HighsAsset : public BaseAsset {
public:
  HighsAsset(SearchController &searchController, FlatZincSpace& fg, const FlatZincOptionsStruct &fopt, unsigned int assetId, unsigned int numThreads);

  ~HighsAsset() override = default;
private:
  SearchController &_searchController;
  unsigned int _numThreads;
  HighsAssetExecutor* executor;
  BaseEngine* _engine{nullptr};
  Highs _highs; // TODO: Move to executor?
};

class HighsAssetExecutor : public Gecode::Support::Runnable {
public:
  HighsAssetExecutor(HighsAsset& asset, SearchController& controller);
  void run() override;

private:
  HighsAsset& _asset;
  SearchController& _controller;
};