#pragma once

#include "BinaryExpression.hpp"

#include <memory>
#include <utility>

namespace ast {
class ExpressionStatement {
public:
    explicit ExpressionStatement(std::unique_ptr<Expression> expr)
        : expr_(std::move(expr))
    {
    }

    Expression const& expression() const
    {
        return *expr_;
    }

private:
    std::unique_ptr<Expression> expr_;
};
}
