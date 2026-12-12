#ifndef QUIET_MODEL_H_INCLUDED
#define QUIET_MODEL_H_INCLUDED

namespace Stockfish::QuietModel {

constexpr int HistoryWeights[2][33] = {
    {-26853, -66, -220, 101, 52, -39, 2, -331, 46, -12, -128, -21, -26, 10, -173, -37, 31, -56, -3, -146, 2, -313, -46, -17, -6, -160, 47, -74, 51, -10, -29, 8, -120},
    {-35017, -81, -72, 112, -52, -9, 5, -223, 151, 57, 134, 13, -63, -12, -86, 31, 30, 37, 46, 20, 0, -127, -166, -23, -69, -2, -74, -3, -201, 33, -61, 22, -37},
};

}  // namespace Stockfish::QuietModel

#endif
