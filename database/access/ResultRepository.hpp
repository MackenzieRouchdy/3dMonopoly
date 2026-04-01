#ifndef RESULT_REPOSITORY_HPP
#define RESULT_REPOSITORY_HPP

#include "Result.hpp"
#include <optional>
#include <vector>

class ResultRepository {
public:
    static int createResult(int gameId, int userId, int rank, int finalAmount);

    static std::optional<Result> findById(int resultId);
    static std::vector<Result> findByGameId(int gameId);
    static std::vector<Result> findByUserId(int userId);

    static bool exists(int resultId);
    static bool deleteResult(int resultId);
};

#endif