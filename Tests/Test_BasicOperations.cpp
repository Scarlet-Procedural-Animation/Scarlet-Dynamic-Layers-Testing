#include "StackBasicOperations.h"
#include "LayerMono.h"

#include "doctest.h"

using namespace DynamicLayers;

namespace Test::BasicOperations
{

template <template <class, template <class, class, class> class> class TStack>
struct TestTraits {};

template<>
struct TestTraits<StackBasicOperations>
{
    using ValueType = int;
    using StackType = typename StackBasicOperations<ValueType, LayerMono>;
    using LayerType = typename LayerMono<ValueType, BlendBasicOperations, StackType>;

    static LayerType makeLayer(BlendBasicOperations type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(type, priority, default_value);
    }
};

template<>
struct TestTraits<StackBasicOperationsToggleable>
{
    using ValueType = int;
    using StackType = typename StackBasicOperationsToggleable<ValueType, LayerMonoToggleable>;
    using LayerType = typename LayerMonoToggleable<ValueType, BlendBasicOperations, StackType>;

    static LayerType makeLayer(BlendBasicOperations type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(LayerMono<ValueType, BlendBasicOperations, StackType>(type, priority, default_value));
    }
};

template<>
struct TestTraits<StackBasicOperationsBlendable>
{
    using ValueType = int;
    using StackType = typename StackBasicOperationsBlendable<ValueType, LayerMonoBlendable>;
    using LayerType = typename LayerMonoBlendable<ValueType, BlendBasicOperations, StackType>;

    static LayerType makeLayer(BlendBasicOperations type, 
        INT priority, const ValueType& default_value = 0)
    {
        return LayerType(LayerMono<ValueType, BlendBasicOperations, StackType>(type, priority, default_value));
    }
};
    

#define TEST_PARAM_LIST \
    TestTraits<StackBasicOperations>, \
    TestTraits<StackBasicOperationsToggleable>, \
    TestTraits<StackBasicOperationsBlendable>


TEST_CASE_TEMPLATE("Basic Operations: Zero value for emtpy stack", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    CHECK_EQ(stack.getValue(), 0);
}

TEST_CASE_TEMPLATE("Basic Operations: Single override layer case is correct", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));

    CHECK_EQ(stack.getValue(), 1);
}

TEST_CASE_TEMPLATE("Basic Operations: Any base layer is override", Test, TEST_PARAM_LIST)
{
    SUBCASE("Add")
    {
        Test::StackType stack;
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));

        CHECK_EQ(stack.getValue(), 1);
    }

    SUBCASE("Multiply")
    {
        Test::StackType stack;
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 1));

        CHECK_EQ(stack.getValue(), 1);
    }
}

TEST_CASE_TEMPLATE("Basic Operations: Multiple layers, first override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
}

TEST_CASE_TEMPLATE("Basic Operations: Multiple layers, multiple overrides", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 2)); // 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 2 + 1 = 3
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after add layer - last", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after add layer - last, override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 2

    CHECK_EQ(stack.getValue(), 1);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after add layer - insert", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 1, 3)); // 1 -> 1 + 3 = 4 -> 4 + 1 = 5

    CHECK_EQ(stack.getValue(), 5);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after add layer - insert, override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 1, 3)); // 3 -> 3 + 1 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after add layer - insert multiple", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 1, 5));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 3)); // 1 -> 1 + 3 = 4 -> 4 * 5 = 20 -> 20 + 1 = 21

    CHECK_EQ(stack.getValue(), 21);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after remove layer", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);

    stack.removeLayer(2); // 1 -> 1 + 1 = 2 -> 2 + 1 = 3 -> 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after remove layer, override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 2)); // 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 2 + 1 = 3
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
    
    stack.removeLayer(3); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 1 = 5 -> 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after remove layer - multiple", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);

    stack.removeLayer(2); // 1 -> 1 + 1 = 2 -> 2 + 1 = 3 -> 3 * 2 = 6
    stack.removeLayer(1); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after value changed", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
    
    stack[3].setValue(2); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 2 = 6 -> 6 * 2 = 12

    CHECK_EQ(stack.getValue(), 12);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after multiple values changed", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
    
    stack[3].setValue(2); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 2 = 6 -> 6 * 2 = 12
    stack[2].setValue(4); // 1 -> 1 + 1 = 2 -> 2 * 4 = 8 -> 8 + 2 = 10 -> 10 * 2 = 20

    CHECK_EQ(stack.getValue(), 20);
}


// THE FOLLOWING TESTS ARE AI GENERATED (and only checked if the fail)
//===============================================================================================================//


TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setType", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    stack[2].setType(BlendBasicOperations::Add); // 1 -> 1 + 1 = 2 -> 2 + 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    stack[2].setType(BlendBasicOperations::Multiply); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setType - override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    stack[2].setType(BlendBasicOperations::Override); // 2

    CHECK_EQ(stack.getValue(), 2);

    stack[2].setType(BlendBasicOperations::Add); // 1 -> 1 + 1 = 2 -> 2 + 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setType - to override on early layer", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 4 + 1 = 5

    CHECK_EQ(stack.getValue(), 5);

    stack[1].setType(BlendBasicOperations::Override); // 1 -> 1 -> 1 * 2 = 2 -> 2 + 1 = 3

    CHECK_EQ(stack.getValue(), 3);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority - move later", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    // Move the Add layer (currently index 1) after the Multiply layer
    stack[1].setPriority(1); // 1 -> 1 * 2 = 2 -> 2 + 1 = 3

    CHECK_EQ(stack.getValue(), 3);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority - move earlier", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 1, 2)); // 1 * 2 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 2, 1));      // 2 + 1 = 3

    CHECK_EQ(stack.getValue(), 3);

    stack[2].setPriority(0); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority - override moved", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    // Move the first Override layer to the end
    stack[0].setPriority(1); // 1 + 1 = 2 -> 2 * 2 = 4 -> override 1 => 1

    CHECK_EQ(stack.getValue(), 1);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority - order index updated", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2));

    // All same priority => order indices are 0, 1, 2
    CHECK_EQ(stack[0].getOrderIndex(), 0);
    CHECK_EQ(stack[1].getOrderIndex(), 1);
    CHECK_EQ(stack[2].getOrderIndex(), 2);

    // Move index 1 to priority 1 (after the Multiply layer)
    stack[1].setPriority(1);

    // The moved layer should now be applied last; the Multiply layer
    // should have shifted to index 1.
    CHECK_EQ(stack[2].getPriority(), 0);
    CHECK_EQ(stack[1].getPriority(), 1);

    // Recalculation still correct
    CHECK_EQ(stack.getValue(), 3); // 1 -> 1 * 2 = 2 -> 2 + 1 = 3
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority - no-op same priority", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    stack[1].setPriority(0); // same priority, should not reorder

    CHECK_EQ(stack.getValue(), 4);
    CHECK_EQ(stack[1].getOrderIndex(), 1);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setType then setPriority", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);

    stack[1].setType(BlendBasicOperations::Multiply); // 1 -> 1 * 1 = 1 -> 1 * 2 = 2
    CHECK_EQ(stack.getValue(), 2);

    stack[1].setPriority(1); // 1 -> 1 * 2 = 2 -> 2 * 1 = 2
    CHECK_EQ(stack.getValue(), 2);

    stack[1].setPriority(-1); // 1 -> 1 * 1 = 1 -> 1 * 2 = 2
    CHECK_EQ(stack.getValue(), 2);
}

TEST_CASE_TEMPLATE("Basic Operations: Recalculate after setPriority then setType", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));      // 1 + 1 = 2
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 2, 2)); // 2 * 2 = 4
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 3, 1));      // 4 + 1 = 5

    CHECK_EQ(stack.getValue(), 5);

    // Move the last Add layer before the Multiply layer (priority 2),
    // but after the Override and the first Add layer.
    stack[3].setPriority(1); // 1 -> 1 + 1 = 2 -> 2 + 1 = 3 -> 3 * 2 = 6
    CHECK_EQ(stack.getValue(), 6);

    // Change it to Multiply
    stack[3].setType(BlendBasicOperations::Multiply); // 1 -> 1 + 1 = 2 -> 2 * 1 = 2 -> 2 * 2 = 4
    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE_TEMPLATE("Basic Operations: Override - value change below top override has no effect", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 1 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 2

    CHECK_EQ(stack.getValue(), 3); // 5 -> override 1 -> +2

    // Recalc starts at the top override, so this value is below it
    stack[0].setValue(100);

    CHECK_EQ(stack.getValue(), 3); // unaffected
}

TEST_CASE_TEMPLATE("Basic Operations: Override - remove top override reveals lower override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10)); // order 2 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 3

    CHECK_EQ(stack.getValue(), 15); // 10 + 5

    stack.removeLayer(2); // remove the top override

    CHECK_EQ(stack.getValue(), 8); // 1 + 2 + 5
}

TEST_CASE_TEMPLATE("Basic Operations: Override - remove only override recalcs from zero", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 1 (only override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 2

    CHECK_EQ(stack.getValue(), 3); // 5 -> override 1 -> +2

    // Recalc starts at the override, leaving cache at order 0 stale
    stack[0].setValue(10);
    CHECK_EQ(stack.getValue(), 3); // still masked

    // Removing the override must recalc from 0, not use the stale cache
    stack.removeLayer(1);

    CHECK_EQ(stack.getValue(), 12); // 10 + 2
}

TEST_CASE_TEMPLATE("Basic Operations: Override - type change below top override, then remove top", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 1 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 2

    CHECK_EQ(stack.getValue(), 3);

    // Becomes an Override, but masked by the top override
    stack[0].setType(BlendBasicOperations::Override);
    CHECK_EQ(stack.getValue(), 3);

    // Now the lower override (order 0) should take effect
    stack.removeLayer(1);
    CHECK_EQ(stack.getValue(), 7); // override 5 + 2
}

TEST_CASE_TEMPLATE("Basic Operations: Override - add override above current top", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1)); // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));      // order 1

    CHECK_EQ(stack.getValue(), 3);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10)); // order 2 (new top)

    CHECK_EQ(stack.getValue(), 10);
}

TEST_CASE_TEMPLATE("Basic Operations: Override - insert layer below top override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 1 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 2

    CHECK_EQ(stack.getValue(), 3); // 5 -> override 1 -> +2

    // Insert at priority -1, i.e. below the override
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -1, 100)); // order 0

    // Order: Add(100) @0, Add(5) @1, Override(1) @2, Add(2) @3
    CHECK_EQ(stack.getValue(), 3); // top override still masks everything below
}

TEST_CASE_TEMPLATE("Basic Operations: Override - type change of top override after stale cache below", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10)); // order 2 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 3

    CHECK_EQ(stack.getValue(), 15); // 10 + 5

    // Recalc starts at the override (order 2), so cache at orders 0..1 is stale
    stack[1].setValue(20);
    CHECK_EQ(stack.getValue(), 15); // still masked

    // Change the top override to Add. Recalc must start from 0, because
    // the cache at orders 0..1 has never been computed with the new values.
    stack[2].setType(BlendBasicOperations::Add);

    CHECK_EQ(stack.getValue(), 36); // 1 + 20 + 10 + 5
}

TEST_CASE_TEMPLATE("Basic Operations: Override - insert below top override then downgrade it", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));       // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));  // order 1 (top override)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));       // order 2

    CHECK_EQ(stack.getValue(), 3);

    // Insert below the override. Its order_index shifts from 1 to 2,
    // but addLayer only does `max(topOverride, new_order)` — no shift.
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -1, 100)); // order 0

    // Order: Add(100)@0, Add(5)@1, Override(1)@2, Add(2)@3
    // topOverrideLayerOrderIndex is still 1 (stale), should be 2
    CHECK_EQ(stack.getValue(), 3); // still passes (override masks)

    // Now downgrade the override. Because topOverrideLayerOrderIndex is stale (1),
    // the check `order_index == topOverrideLayerOrderIndex` fails (2 != 1),
    // so topOverrideLayerOrderIndex is never recomputed.
    stack[1].setType(BlendBasicOperations::Add);

    // Correct: 100 + 5 + 1 + 2 = 108
    CHECK_EQ(stack.getValue(), 108);
}

TEST_CASE_TEMPLATE("Basic Operations: Value change on top override propagates", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));        // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10));  // id 1 (top)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 3));        // id 2
    CHECK_EQ(stack.getValue(), 13);

    stack[1].setValue(100);
    CHECK_EQ(stack.getValue(), 103);
}

TEST_CASE_TEMPLATE("Basic Operations: Value change on non-top override is masked", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 5));   // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10));  // id 1 (top)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));        // id 2
    CHECK_EQ(stack.getValue(), 12);

    stack[0].setValue(100);                                         // masked
    CHECK_EQ(stack.getValue(), 12);
}

TEST_CASE_TEMPLATE("Basic Operations: Remove layer between two overrides", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));        // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 5));   // id 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 100));      // id 2 (between)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 10));  // id 3 (top)
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));        // id 4
    CHECK_EQ(stack.getValue(), 12);                                 // masked by top

    stack.removeLayer(2);                                           // still masked
    CHECK_EQ(stack.getValue(), 12);

    stack.removeLayer(3);                                           // middle override surfaces
    CHECK_EQ(stack.getValue(), 7);                                  // override 5 + 2
}

TEST_CASE_TEMPLATE("Basic Operations: All overrides — last wins", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 2));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 3));
    CHECK_EQ(stack.getValue(), 3);
}


TEST_CASE_TEMPLATE("Basic Operations: Remove all layers returns zero and stack is reusable", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 5));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 3));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 2));
    CHECK_EQ(stack.getValue(), 16);

    stack.removeLayer(0);
    stack.removeLayer(1);
    stack.removeLayer(2);
    CHECK_EQ(stack.getValue(), 0);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 7));        // reused after empty
    CHECK_EQ(stack.getValue(), 7);
}

TEST_CASE_TEMPLATE("Basic Operations: Remove by id after a mid-stack removal", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    INT idA = stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 1));
    INT idB = stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 10));
    INT idC = stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));
    CHECK_EQ(stack.getValue(), 12);                                 // 1 * 10 + 2

    stack.removeLayer(idB);                                         // remove the Multiply by id
    CHECK_EQ(stack.getValue(), 3);                                  // 1 + 2

    // idA and idC must still resolve to the surviving layers
    stack[idA].setValue(5);
    CHECK_EQ(stack.getValue(), 7);
}


TEST_CASE_TEMPLATE("Basic Operations: Priority swap reorders non-commutative operations", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 10));       // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 1, 3));   // id 1
    CHECK_EQ(stack.getValue(), 30);                                 // 10 * 3

    stack[1].setPriority(-1);                                       // Multiply moves first
    CHECK_EQ(stack.getValue(), 13);                                 // 3 + 10
}

TEST_CASE_TEMPLATE("Basic Operations: Negative and gapped priorities", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -100, 2));     // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 3));   // id 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 100, 5));      // id 2
    CHECK_EQ(stack.getValue(), 11);                                 // 2 * 3 + 5

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -50, 10));     // id 3
    CHECK_EQ(stack.getValue(), 41);                                 // ((2 + 10) * 3) + 5
}

TEST_CASE_TEMPLATE("Basic Operations: Move base layer up", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));        // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 5));   // id 1
    CHECK_EQ(stack.getValue(), 10);                                 // 2 * 5

    stack[0].setPriority(1);                                        // Add moves after Multiply
    CHECK_EQ(stack.getValue(), 7);                                  // 5 + 2
}

TEST_CASE_TEMPLATE("Basic Operations: Interleaved type/priority/value changes", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 1));   // id 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 2));        // id 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 3));   // id 2
    CHECK_EQ(stack.getValue(), 9);                                  // (1 + 2) * 3

    stack[2].setType(BlendBasicOperations::Add);                    // 1 + 2 + 3
    CHECK_EQ(stack.getValue(), 6);

    stack[1].setPriority(1);                                        // Ovr(1), Add(3), Add(2)
    CHECK_EQ(stack.getValue(), 6);

    stack[2].setPriority(-1);                                       // Add(3), Ovr(1), Add(2)
    CHECK_EQ(stack.getValue(), 3);

    stack[0].setType(BlendBasicOperations::Multiply);               // Add(3), Mul(1), Add(2)
    CHECK_EQ(stack.getValue(), 5);                                  // 3 * 1 + 2
}

TEST_CASE_TEMPLATE("Basic Operations: getValue is idempotent", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 3));
    CHECK_EQ(stack.getValue(), 15);
    CHECK_EQ(stack.getValue(), 15);
    CHECK_EQ(stack.getValue(), 15);
}

TEST_CASE_TEMPLATE("Basic Operations: Zero-valued base and negative values", Test, TEST_PARAM_LIST)
{
    SUBCASE("Zero-valued Multiply base") {
        Test::StackType stack;
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 0));
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));
        CHECK_EQ(stack.getValue(), 5);
    }
    SUBCASE("Negative values") {
        Test::StackType stack;
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, -5));
        stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 3));
        CHECK_EQ(stack.getValue(), -2);
    }
}

} // namespace Test::BasicOperations