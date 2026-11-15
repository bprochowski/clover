#pragma once

#include "ExpressionStatement.hpp"
#include "Return.hpp"
#include "Variable.hpp"

#include <variant>
#include <vector>

namespace ast {
class If;
class While;
}

using Statement = std::variant<ast::Variable, ast::Return, ast::If, ast::While, ast::ExpressionStatement>;
using StatementList = std::vector<Statement>;
