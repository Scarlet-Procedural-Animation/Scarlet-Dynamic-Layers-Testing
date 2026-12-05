#include "StackBase.h"
#include "LayerMono.h"
#include "StackBasicOperations.h"

#include "doctest.h"

using namespace DynamicLayers;

namespace Test::StackBase
{

// Test Wrapper for Stack Base (to allow instantiation)
template<typename TOutValue, template <class, class, class> class TLayer>
class StackBaseTest final : public sb::StackBase<TOutValue, char, TLayer, StackBaseTest<TOutValue, TLayer>>
{
public:
    StackBaseTest() {}
    virtual ~StackBaseTest() override {}
};


template <template <class, template <class, class, class> class> class TStack>
struct TestTraits {};

template<>
struct TestTraits<StackBaseTest>
{
    using ValueType = int;
    using BlendType = char;
    using StackType = typename StackBaseTest<ValueType, LayerMono>;
    using LayerType = typename LayerMono<ValueType, BlendType, StackType>;

    static LayerType makeLayer(int type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(static_cast<BlendType>(type), priority, default_value);
    }
};

template<>
struct TestTraits<StackBasicOperations>
{
    using ValueType = int;
    using BlendType = BlendBasicOperations;
    using StackType = typename StackBasicOperations<ValueType, LayerMono>;
    using LayerType = typename LayerMono<ValueType, BlendType, StackType>;


    static LayerType makeLayer(int type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(static_cast<BlendType>(type), priority, default_value);
    }
};

template<>
struct TestTraits<StackBasicOperationsToggleable>
{
    using ValueType = int;
    using BlendType = BlendBasicOperations;
    using StackType = typename StackBasicOperationsToggleable<ValueType, LayerMonoToggleable>;
    using LayerType = typename LayerMonoToggleable<ValueType, BlendType, StackType>;

    static LayerType makeLayer(int type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(LayerMono<ValueType, BlendType, StackType>(static_cast<BlendType>(type), priority, default_value));
    }
};

template<>
struct TestTraits<StackBasicOperationsBlendable>
{
    using ValueType = int;
    using BlendType = BlendBasicOperations;
    using StackType = typename StackBasicOperationsBlendable<ValueType, LayerMonoBlendable>;
    using LayerType = typename LayerMonoBlendable<ValueType, BlendType, StackType>;

    static LayerType makeLayer(int type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(LayerMono<ValueType, BlendType, StackType>(static_cast<BlendType>(type), priority, default_value));
    }
};


#define TEST_PARAM_LIST \
    TestTraits<StackBaseTest>, \
    TestTraits<StackBasicOperations>, \
    TestTraits<StackBasicOperationsToggleable>, \
    TestTraits<StackBasicOperationsBlendable>


TEST_CASE_TEMPLATE("Stack Base - Empty by default", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    CHECK(stack.size() == 0);
}

TEST_CASE_TEMPLATE("Stack Base - Can add & access layers", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    int num_layers = 3;
    for (int i = 0; i < num_layers; i++)
        stack.addLayer(Test::makeLayer(i, i));

    CHECK(stack.size() == num_layers);

    for (int i = 0; i < num_layers; i++)
        REQUIRE_NOTHROW(stack[i]);

    for (int i = 0; i < num_layers; i++)
    {
        CHECK(static_cast<int>(stack[i].getType()) == i);
        CHECK(stack[i].getPriority() == i);
    }
}

TEST_CASE_TEMPLATE("Stack Base - Can remove layers", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    int num_layers = 3;
    std::vector<INT> layer_ids;
    for (int i = 0; i < num_layers; i++)
        layer_ids.push_back(stack.addLayer(Test::makeLayer(i, i)));

    CHECK(stack.size() == num_layers);

    for (int i = 0; i < num_layers; i++)
    {
        stack.removeLayer(layer_ids[i]);
        CHECK(stack.size() == num_layers - (i + 1));
    }
}


TEST_CASE_TEMPLATE("Stack Base - Can access order", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    CHECK_NOTHROW(stack.getOrder());
}

TEST_CASE_TEMPLATE("Stack Base - Same priority layers are ordered in the introduction order", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    REQUIRE_NOTHROW(stack.getOrder());

    std::vector<INT> layer_ids;
    int num_layers = 3;
    for (int i = 0; i < num_layers; i++)
        layer_ids.push_back(stack.addLayer(Test::makeLayer(0, 0)));

    for (int i = 0; i < num_layers; i++)
    {
        CHECK(stack.getOrder()[i] == layer_ids[i]);
    }
}

TEST_CASE_TEMPLATE("Stack Base - Unique priority layers are ordered correctly", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    REQUIRE_NOTHROW(stack.getOrder());

    std::vector<INT> priorities = {3, 1, 2, 0};
    std::vector<INT> correct_order = {3, 1, 2, 0};

    for (int i = 0; i < priorities.size(); i++)
        stack.addLayer(Test::makeLayer(0, priorities[i]));

    for (int i = 0; i < priorities.size(); i++)
    {
        CHECK(stack.getOrder()[i] == correct_order[i]);
    }
}

TEST_CASE_TEMPLATE("Stack Base - Duplicate priority layers are ordered correctly", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    REQUIRE_NOTHROW(stack.getOrder());

    std::vector<INT> priorities = {3, 1, 3, 0, 2, 1};
    std::vector<INT> correct_order = {3, 1, 5, 4, 0, 2};

    for (int i = 0; i < priorities.size(); i++)
        stack.addLayer(Test::makeLayer(0, priorities[i]));

    for (int i = 0; i < priorities.size(); i++)
    {
        CHECK(stack.getOrder()[i] == correct_order[i]);
    }
}

TEST_CASE_TEMPLATE("Stack Base - Stack order handles layer removal correctly", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    REQUIRE_NOTHROW(stack.getOrder());

    std::vector<INT> priorities = {3, 1, 3, 0, 2, 1};
    std::vector<INT> correct_order = {3, 1, 4, 0, 2}; // Layer 5 is removed

    for (int i = 0; i < priorities.size(); i++)
        stack.addLayer(Test::makeLayer(0, priorities[i]));

    stack.removeLayer(5);

    for (int i = 0; i < correct_order.size(); i++)
    {
        CHECK(stack.getOrder()[i] == correct_order[i]);
    }
}


TEST_CASE_TEMPLATE("Stack Base - Indices are freed and reused after removal", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    REQUIRE_NOTHROW(stack.getOrder());

    int num_layers = 3;
    for (int i = 0; i < num_layers; i++)
        stack.addLayer(Test::makeLayer(0, 0));

    stack.removeLayer(1); // Remove middle layer

    // Newly added layer shall have id = 1
    CHECK(stack.addLayer(Test::makeLayer(0, 0)) == 1);
    CHECK(stack.size() == num_layers); // Stack has same size as before
}

} // namespace Test::StackBase