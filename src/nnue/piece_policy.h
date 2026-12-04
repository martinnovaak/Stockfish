#ifndef PIECE_POLICY_H_INCLUDED
#define PIECE_POLICY_H_INCLUDED

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <limits>

#include "../position.h"
#include "../types.h"
#include "network.h"
#include "piece_policy_weights.h"

namespace Stockfish::PiecePolicy {

using Counts = std::array<int, PieceCount>;

inline int piece_index(const Position& pos, Move move) {
    static_assert(PieceCount == KING - PAWN + 1);
    return type_of(pos.piece_on(move.from_sq())) - PAWN;
}

inline std::array<double, PieceCount> predict(const Position&                pos,
                                              const Counts&                  counts,
                                              const Eval::NNUE::Network&     network,
                                              Eval::NNUE::AccumulatorStack&  accumulators,
                                              Eval::NNUE::AccumulatorCaches& caches) {
    static_assert(ActivationCount == Eval::NNUE::NetworkArchitecture::FC_1_OUTPUTS);

    u8          activations[ActivationCount];
    int         layerStack;
    const Value rawEval = network.evaluate(pos, accumulators, caches, activations, &layerStack);
    const auto* stack =
      std::find_if(std::begin(Stacks), std::end(Stacks),
                   [layerStack](const auto& entry) { return entry.id == layerStack; });

    std::array<double, PieceCount + 2> features;
    for (int p = 0; p < PieceCount; ++p)
        features[p] = std::log1p(counts[p]);
    features[PieceCount]     = std::tanh(rawEval / 640.0);
    features[PieceCount + 1] = std::abs(features[PieceCount]);

    std::array<double, PieceCount> logits;
    for (int p = 0; p < PieceCount; ++p)
    {
        if (!counts[p])
        {
            logits[p] = -std::numeric_limits<double>::infinity();
            continue;
        }

        double logit = Prior[p];
        for (usize i = 0; i < features.size(); ++i)
            logit += features[i] * CheapWeights[i][p];
        if (stack != std::end(Stacks))
        {
            logit += stack->bias[p];
            for (int i = 0; i < ActivationCount; ++i)
                logit += activations[i] * stack->activation[p][i];
        }
        logits[p] = logit;
    }

    return logits;
}

}  // namespace Stockfish::PiecePolicy

#endif  // #ifndef PIECE_POLICY_H_INCLUDED
