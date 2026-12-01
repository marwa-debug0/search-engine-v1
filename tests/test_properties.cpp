#include <catch2/catch_test_macros.hpp>
#include <rapidcheck.h>

#include "search_engine/posting_list_ops.hpp"

#include <algorithm>
#include <vector>

TEST_CASE("Posting list intersection is commutative") {
    rc::check("A intersection B equals B intersection A",
        [](std::vector<int> a, std::vector<int> b) {
            auto normalize = [](std::vector<int> &values) {
                std::sort(values.begin(), values.end());
                values.erase(
                    std::unique(values.begin(), values.end()),
                    values.end()
                );
            };

            normalize(a);
            normalize(b);

            RC_ASSERT(
                intersect_posting_lists(a, b) ==
                intersect_posting_lists(b, a)
            );
        }
    );
}
