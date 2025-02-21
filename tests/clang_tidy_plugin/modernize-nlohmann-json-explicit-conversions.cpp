// SPDX-FileCopyrightText: 2025-2026 Mike Crowe
// SPDX-License-Identifier: MIT

#include <nlohmann/json.hpp>
#include <optional>

using nlohmann::json;

namespace
{
    struct MyStruct
    {
        int i1;
        int i2;
    };

    void from_json(const json &j, MyStruct &ms)
    {
        j.at("i1").get_to(ms.i1);
        j.at("i2").get_to(ms.i2);
    }
}

namespace my_namespace
{
    struct MyStruct
    {
        int i1;
        int i2;
    };

    void from_json(const json &j, MyStruct &ms)
    {
        j.at("i1").get_to(ms.i1);
        j.at("i2").get_to(ms.i2);
    }
}

struct MyGlobalStruct
{
    int i1;
    int i2;
};

void from_json(const json &j, MyGlobalStruct &ms)
{
    j.at("i1").get_to(ms.i1);
    j.at("i2").get_to(ms.i2);
}

int get_int(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

int get_int_cpp_cast(json& j)
{
    return static_cast<int>(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

int get_int_c_cast(json& j)
{
    return (int)j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

int get_int_functional_cast(json& j)
{
    return int(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

int get_int_functional_cast_expression(json& j)
{
    return int(j) + 1;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>() + 1;
}

int get_int_constructor_cast(json& j)
{
    return int{j};
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

int get_int_const_cast_type(json& j)
{
    return static_cast<const int>(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

typedef int MyInt;

MyInt get_int_typedef_cast(json& j)
{
    return (MyInt)j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<int>();
}

std::string get_string_cpp_cast(json& j)
{
    return static_cast<std::string>(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::string>();
}

std::string get_string_c_cast(json& j)
{
    return (std::string)j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::string>();
}

std::string get_string_functional_cast(json& j)
{
    return std::string(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::string>();
}

std::string get_string_constructor_cast(json& j)
{
    return std::string{j};
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::string>();
}

int get_int_ptr_cast(json* j)
{
    return (int)*j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j->get<int>();
}

int get_int_iterator_cast(json::iterator i)
{
    return static_cast<int>(*i);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return i->get<int>();
}

int get_int_at(json j)
{
    return j.at("value");
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.at("value").get<int>();
}

int get_int_property(json j)
{
    return j["value"];
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j["value"].get<int>();
}

int get_int_find(json j)
{
    return *j.find("value");
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.find("value")->get<int>();
}

// A cast to a different type that is constructed from the result of the
// conversion is still required, so only the conversion is fixed.
struct FromInt
{
    explicit FromInt(int) {}
};

FromInt get_from_int_cpp_cast(json& j)
{
    return static_cast<FromInt>(j);
    // CHECK-MESSAGES: [[@LINE-1]]:33: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return static_cast<FromInt>(j.get<int>());
}

FromInt get_from_int_functional_cast(json& j)
{
    return FromInt(j);
    // CHECK-MESSAGES: [[@LINE-1]]:20: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return FromInt(j.get<int>());
}

FromInt get_from_int_c_cast(json& j)
{
    return (FromInt)j;
    // CHECK-MESSAGES: [[@LINE-1]]:21: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (FromInt)j.get<int>();
}

FromInt get_from_int_constructor_cast(json& j)
{
    return FromInt{j};
    // CHECK-MESSAGES: [[@LINE-1]]:20: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return FromInt{j.get<int>()};
}

struct OneInt
{
    int i;
};

OneInt get_one_int_aggregate(json& j)
{
    return OneInt{j};
    // CHECK-MESSAGES: [[@LINE-1]]:19: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return OneInt{j.get<int>()};
}

OneInt get_one_int_aggregate_compound_literal(json& j)
{
    return (OneInt){j};
    // CHECK-MESSAGES: [[@LINE-1]]:21: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (OneInt){j.get<int>()};
}

std::string get_string(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::string>();
}

std::vector<std::string> get_string_vector(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::vector<std::string> should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<std::vector<std::string>>();
}

std::vector<std::string> get_string_vector_cast(json* j)
{
    return static_cast<std::vector<std::string>>(*j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::vector<std::string> should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j->get<std::vector<std::string>>();
}

MyStruct get_anonymous_namespace_struct(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to MyStruct should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<MyStruct>();
}

my_namespace::MyStruct get_named_namespace_struct(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to my_namespace::MyStruct should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<my_namespace::MyStruct>();
}

MyGlobalStruct get_global_namespace_struct(json& j)
{
    return j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to MyGlobalStruct should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j.get<MyGlobalStruct>();
}

int get_int_ptr(json* j)
{
    return *j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j->get<int>();
}

int get_int_ptr_expr(json* j)
{
    return *(j + 1);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (j + 1)->get<int>();
}

int get_int_ptr_parentheses(json* j)
{
    return (*j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return j->get<int>();
}

int get_int_ptr_ptr(json** j)
{
    return **j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (*j)->get<int>();
}

int get_int_deref_cast(void* j)
{
    return *(json*)j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return ((json*)j)->get<int>();
}

int get_int_deref_new()
{
    // No sensible code should ever do this, but we might as well make sure that it is fixed correctly.
    return *new json(42);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (new json(42))->get<int>();
}

int get_int_iterator_parentheses(json::iterator i)
{
    return (*i);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return i->get<int>();
}

int get_int_iterator(json::iterator i)
{
    return *i;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return i->get<int>();
}

int get_int_fn()
{
    extern json get_json();
    return get_json();
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return get_json().get<int>();
}

double get_double_fn_ref()
{
    extern nlohmann::json& get_json_ref();
    return get_json_ref();
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to double should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return get_json_ref().get<double>();
}

std::string get_string_fn_ptr()
{
    extern json* get_json_ptr();
    return *get_json_ptr();
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to std::string should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return get_json_ptr()->get<std::string>();
}

bool call_other_member(nlohmann::json& j)
{
    return j.is_array();
}

bool call_other_member_ptr(nlohmann::json* j)
{
    return j->is_array();
}

bool call_other_member_iterator(json::iterator i)
{
    return i->is_array();
}

int implicit_bool(json &j)
{
    if (j)
    // CHECK-MESSAGES: [[@LINE-1]]:9: warning: implicit nlohmann::json conversion to bool should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: if (j.get<bool>())
        return 1;
    else
        return 0;
}

int assignment(json &j)
{
    json k;
    return k = j;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (k = j).get<int>();
}

int conditional_deref(bool cond, json *j1, json *j2)
{
    return cond ? *j1 : *j2;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? *j1 : *j2).get<int>();
}

int conditional_at(bool cond, json &j1, json &j2)
{
    return cond ? j1.at("value") : j2.at("value");
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? j1.at("value") : j2.at("value")).get<int>();
}

int conditional_property(bool cond, json &j1, json &j2)
{
    return cond ? j1["value"] : j2["value"];
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? j1["value"] : j2["value"]).get<int>();
}

int conditional_nested(bool c1, bool c2, json &j1, json *j2, json &j3)
{
    return c1 ? j1 : (c2 ? *j2 : j3);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (c1 ? j1 : (c2 ? *j2 : j3)).get<int>();
}

int conditional_cast(bool cond, json &j1, json &j2)
{
    return static_cast<int>(cond ? j1 : j2);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? j1 : j2).get<int>();
}

int conditional_throw(bool cond, json *j)
{
    return cond ? *j : throw 42;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? *j : throw 42).get<int>();
}

int parenthesised_conditional(bool cond, json &j1, json &j2)
{
    return (cond ? j1 : j2);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (cond ? j1 : j2).get<int>();
}

json operator*(const MyStruct &a, const MyStruct &b)
{
    return {a.i1};
}

int overloaded_multiply_operator()
{
    return MyStruct{}*MyStruct{};
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return (MyStruct{}*MyStruct{}).get<int>();
}

// Conversions in templates that don't depend on the template parameters are
// fixed, but only diagnosed once.
template <typename T>
int templated_not_dependent(json &j)
{
    int i = j;
    // CHECK-MESSAGES: [[@LINE-1]]:13: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: int i = j.get<int>();
    return i;
}

int templated_not_dependent_test(json &j)
{
    return templated_not_dependent<double>(j) + templated_not_dependent<int>(j);
}

// Conversions in templates that depend on the template parameters are
// diagnosed for each instantiation but not fixed since a fix for one
// instantiation would break the others. The unfixed code can't be
// compiled once implicit conversions are disabled.
#if !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0
template <typename T>
T templated_once(json &j)
{
    T t = j;
    // CHECK-MESSAGES: [[@LINE-1]]:11: warning: implicit nlohmann::json conversion to templated type should be explicit [modernize-nlohmann-json-explicit-conversions]
    return t;
}

int templated_once_test(json &j)
{
    return templated_once<int>(j);
}

template <typename T>
T templated_multiple(json &j)
{
    T t = j;
    // CHECK-MESSAGES: [[@LINE-1]]:11: warning: implicit nlohmann::json conversion to templated type should be explicit [modernize-nlohmann-json-explicit-conversions]
    return t;
}

double templated_double_test(json &j)
{
    return templated_multiple<double>(j);
}

int templated_int_test(json &j)
{
    return templated_multiple<int>(j);
}
#endif

#define CONVERSION_OUTSIDE_MACRO(j) j["value"]

int conversion_outside_macro(json &j)
{
    return CONVERSION_OUTSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:37: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CONVERSION_OUTSIDE_MACRO(j).get<int>();
}

#define CONVERSION_INSIDE_MACRO(j) static_cast<int>(j)

// The conversion is diagnosed, but not fixed since that would require changing
// the macro definition.
int conversion_inside_macro_not_fixed(json &j)
{
    return CONVERSION_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CONVERSION_INSIDE_MACRO(j);
}

json global_json;

// An implicit conversion inside a macro definition is diagnosed, but not fixed, so it won't compile when we set JSON_USE_IMPLICIT_CONVERSIONS=0
#if !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0
#define IMPLICIT_CONVERSION_INSIDE_MACRO(j) const int value = j["value"]

int implicit_conversion_inside_macro_not_fixed(json &j)
{
    IMPLICIT_CONVERSION_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:38: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: IMPLICIT_CONVERSION_INSIDE_MACRO(j);
    return value;
}

#define DECLARE_FROM_GLOBAL_JSON int d = global_json;

int implicit_conversion_of_global_inside_macro_not_fixed()
{
    DECLARE_FROM_GLOBAL_JSON
    // CHECK-MESSAGES: [[@LINE-1]]:5: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: {{^}}    DECLARE_FROM_GLOBAL_JSON{{$}}
    return d;
}
#endif //  !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0

void take_int(int);

#define CALL_TAKE_INT(x) take_int(x)

void conversion_of_macro_argument(json &j)
{
    CALL_TAKE_INT(j);
    // CHECK-MESSAGES: [[@LINE-1]]:19: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: CALL_TAKE_INT(j.get<int>());
}

#define GLOBAL_JSON global_json

int conversion_of_object_like_macro()
{
    int i = GLOBAL_JSON;
    // CHECK-MESSAGES: [[@LINE-1]]:13: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: int i = GLOBAL_JSON.get<int>();
    return i;
}

int cast_of_object_like_macro()
{
    return static_cast<int>(GLOBAL_JSON);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return GLOBAL_JSON.get<int>();
}

#define C_CAST_INSIDE_MACRO(x) (int)(x)

int c_cast_inside_macro_not_fixed(json &j)
{
    return C_CAST_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return C_CAST_INSIDE_MACRO(j);
}

#define CAST_OF_GLOBAL_INSIDE_MACRO static_cast<int>(global_json)

int cast_of_global_inside_macro_not_fixed()
{
    return CAST_OF_GLOBAL_INSIDE_MACRO;
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CAST_OF_GLOBAL_INSIDE_MACRO;
}

#define CAST_PLUS_ONE_INSIDE_MACRO(x) static_cast<int>(x) + 1

int cast_inside_larger_macro_not_fixed(json &j)
{
    return CAST_PLUS_ONE_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CAST_PLUS_ONE_INSIDE_MACRO(j);
}

// A conversion inside a macro used in a template is only diagnosed once,
// rather than again for each instantiation.
template <typename T>
int templated_conversion_inside_macro_not_fixed(json &j)
{
    return CONVERSION_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CONVERSION_INSIDE_MACRO(j);
}

#define CAST_TO_T_INSIDE_MACRO(x) static_cast<T>(x)

template <typename T>
T templated_dependent_conversion_inside_macro_not_fixed(json &j)
{
    return CAST_TO_T_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:12: warning: implicit nlohmann::json conversion to templated type should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return CAST_TO_T_INSIDE_MACRO(j);
}

double templated_conversion_inside_macro_test(json &j)
{
    return templated_conversion_inside_macro_not_fixed<int>(j) +
           templated_conversion_inside_macro_not_fixed<double>(j) +
           templated_dependent_conversion_inside_macro_not_fixed<int>(j) +
           templated_dependent_conversion_inside_macro_not_fixed<double>(j);
}


#if !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0
#define IMPLICIT_RETURN_INSIDE_MACRO(x) return x["value"]

int implicit_return_inside_macro_not_fixed(json &j)
{
    IMPLICIT_RETURN_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:34: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: {{^}}    IMPLICIT_RETURN_INSIDE_MACRO(j);{{$}}
}

int add_one(int);

#define IMPLICIT_ADD_ONE_PLUS_ONE_INSIDE_MACRO(x) add_one(x["value"]) + 1

int implicit_conversion_inside_larger_macro_not_fixed(json &j)
{
    return IMPLICIT_ADD_ONE_PLUS_ONE_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:51: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: return IMPLICIT_ADD_ONE_PLUS_ONE_INSIDE_MACRO(j);
}

template <typename T>
int templated_implicit_conversion_inside_macro_not_fixed(json &j)
{
    IMPLICIT_RETURN_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:34: warning: implicit nlohmann::json conversion to int should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: {{^}}    IMPLICIT_RETURN_INSIDE_MACRO(j);{{$}}
}

#define IMPLICIT_DECLARE_T_INSIDE_MACRO(x) T t = x["value"]

template <typename T>
T templated_dependent_implicit_conversion_inside_macro_not_fixed(json &j)
{
    IMPLICIT_DECLARE_T_INSIDE_MACRO(j);
    // CHECK-MESSAGES: [[@LINE-1]]:37: warning: implicit nlohmann::json conversion to templated type should be explicit [modernize-nlohmann-json-explicit-conversions]
    // CHECK-FIXES: {{^}}    IMPLICIT_DECLARE_T_INSIDE_MACRO(j);{{$}}
    return t;
}

double templated_implicit_conversion_inside_macro_test(json &j)
{
    return templated_implicit_conversion_inside_macro_not_fixed<int>(j) +
           templated_implicit_conversion_inside_macro_not_fixed<double>(j) +
           templated_dependent_implicit_conversion_inside_macro_not_fixed<int>(j) +
           templated_dependent_implicit_conversion_inside_macro_not_fixed<double>(j);
}
#endif // !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0

#if !defined(JSON_USE_IMPLICIT_CONVERSIONS) || JSON_USE_IMPLICIT_CONVERSIONS != 0
// This is not fixed because the conversion happens inside a system header.
std::optional<int> optional_test(const nlohmann::json &j)
{
  const auto &it = j.find("value");
  if (it != j.end())
      return *it;
  else
      return std::nullopt;
}
#endif
