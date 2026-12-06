#include "StackBasicOperations.h"
#include "LayerMono.h"

#include "doctest.h"

using namespace DynamicLayers;

namespace Test::BasicOperations::Toggleable
{

// Blendable stack is also toggleable

template <template <class, template <class, class, class> class> class TStack>
struct TestTraits {};

template<>
struct TestTraits<StackBasicOperationsToggleable>
{
    using ValueType = int;
    using StackType = typename StackBasicOperationsToggleable<ValueType, LayerMonoToggleable>;
    using LayerType = typename LayerMonoToggleable<ValueType, BlendBasicOperations, StackType>;

    static LayerType makeLayer(BlendBasicOperations type, 
        INT priority, const ValueType& default_value = 0, bool default_enabled = true)
    {
        return LayerType(LayerMono<ValueType, BlendBasicOperations, StackType>(type, priority, default_value), default_enabled);
    }
};

template<>
struct TestTraits<StackBasicOperationsBlendable>
{
    using ValueType = int;
    using StackType = typename StackBasicOperationsBlendable<ValueType, LayerMonoBlendable>;
    using LayerType = typename LayerMonoBlendable<ValueType, BlendBasicOperations, StackType>;

    static LayerType makeLayer(BlendBasicOperations type, 
        INT priority, const ValueType& default_value = 0, bool default_enabled = true, FLOAT default_blend = 1.f)
    {
        return LayerType(LayerMono<ValueType, BlendBasicOperations, StackType>(type, priority, default_value), default_blend, default_enabled);
    }
};
    

#define TEST_PARAM_LIST \
    TestTraits<StackBasicOperationsToggleable>, \
    TestTraits<StackBasicOperationsBlendable>


TEST_CASE_TEMPLATE("Basic Operations Toggleable: Default-enabled layer behaves like normal stack", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 1));                     // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 1));                          // order 1
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 2));                     // order 2

    CHECK_EQ(stack.getValue(), 4);                                   // (1 + 1) * 2
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Single enabled layer returns its value", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 5));

    CHECK_EQ(stack.getValue(), 5);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Single Multiply layer as base returns its value", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 7));

    CHECK_EQ(stack.getValue(), 7);                                   // base is direct, not 0 * 7
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Disabling a non-base layer skips it", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 1));                     // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 4));                          // order 1
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 2));                     // order 2

    CHECK_EQ(stack.getValue(), 10);                                  // (1 + 4) * 2

    stack[1].setEnabled(false);
    CHECK_EQ(stack.getValue(), 2);                                   // 1 * 2

    stack[1].setEnabled(true);
    CHECK_EQ(stack.getValue(), 10);                                  // back to 10
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Disabling the base layer promotes the next enabled layer", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 10));                         // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 5));                     // order 1

    CHECK_EQ(stack.getValue(), 50);                                  // 10 * 5

    stack[0].setEnabled(false);
    CHECK_EQ(stack.getValue(), 5);                                   // Multiply(5) is now base

    stack[0].setEnabled(true);
    CHECK_EQ(stack.getValue(), 50);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Disabling all layers returns zero", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 5));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 3));                          // order 1

    CHECK_EQ(stack.getValue(), 8);

    stack[0].setEnabled(false);
    stack[1].setEnabled(false);
    CHECK_EQ(stack.getValue(), 0);                                   // not stale cache
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Re-enabling after all disabled recovers", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 3));                     // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 4));                          // order 1

    CHECK_EQ(stack.getValue(), 7);

    stack[0].setEnabled(false);
    stack[1].setEnabled(false);
    CHECK_EQ(stack.getValue(), 0);

    stack[1].setEnabled(true);
    CHECK_EQ(stack.getValue(), 4);                                   // Add(4) is now base

    stack[0].setEnabled(true);
    CHECK_EQ(stack.getValue(), 7);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Disabled Override layer does not mask below it", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 5));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 100));                   // order 1 (would mask)
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 2));                          // order 2

    CHECK_EQ(stack.getValue(), 102);                                 // 100 + 2

    stack[1].setEnabled(false);
    CHECK_EQ(stack.getValue(), 7);                                   // 5 + 2

    stack[1].setEnabled(true);
    CHECK_EQ(stack.getValue(), 102);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Priority change preserves first-enabled semantics", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 1));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 10));                    // order 1

    CHECK_EQ(stack.getValue(), 10);                                  // 1 * 10

    stack[0].setEnabled(false);                                      // only Multiply enabled
    CHECK_EQ(stack.getValue(), 10);                                  // base is Multiply(10)

    // Move Multiply to the front. firstEnabledLayer must follow it to 0.
    stack[1].setPriority(-1);
    CHECK_EQ(stack[1].getOrderIndex(), 0);
    CHECK_EQ(stack.getValue(), 10);                                  // still just Multiply(10)
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Priority change with disabled layer in the middle", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 5));                     // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 100, false));                 // order 1, disabled
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 3));                          // order 2

    CHECK_EQ(stack.getValue(), 8);                                   // 5 + 3

    // Move the disabled layer to priority -1 (order 0). firstEnabledLayer
    // should shift from 0 to 1 because the base layer moved down.
    stack[1].setPriority(-1);
    CHECK_EQ(stack.getValue(), 8);                                   // still 5 + 3
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Priority change on the first enabled layer", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 1, false));              // order 0, disabled
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 4));                          // order 1 (first enabled)
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 2));                          // order 2

    CHECK_EQ(stack.getValue(), 6);                                   // 4 + 2

    // Move the first enabled layer to priority 1 (after order 2)
    stack[1].setPriority(1);
    CHECK_EQ(stack.getValue(), 6);                                   // disabled(0), Add(2), Add(4)
    CHECK_EQ(stack[1].getOrderIndex(), 2);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Type change to disabled override does not mask", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 5));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 2));                          // order 1
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 10, false));             // order 2, disabled

    CHECK_EQ(stack.getValue(), 7);

    // A disabled layer becoming Override must not become the top override.
    stack[2].setType(BlendBasicOperations::Override);
    CHECK_EQ(stack.getValue(), 7);                                   // must NOT become 0
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Type change of enabled layer below a disabled override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 1));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 10, false));             // order 1, disabled override
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 3));                          // order 2

    CHECK_EQ(stack.getValue(), 4);                                   // 1 + 3

    // Turn order 0 into an enabled override; it should become the top.
    stack[0].setType(BlendBasicOperations::Override);
    CHECK_EQ(stack.getValue(), 4);                                   // override 1, + 3

    stack[0].setValue(100);
    CHECK_EQ(stack.getValue(), 103);                                 // override 100 + 3
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Type change from top override to Add unmasks below", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 5));                          // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 100));                   // order 1 (top)
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 2));                          // order 2

    CHECK_EQ(stack.getValue(), 102);

    stack[1].setType(BlendBasicOperations::Add);                     // now non-override
    CHECK_EQ(stack.getValue(), 107);                                 // 5 + 100 + 2
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Inserting a disabled layer before first-enabled", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Override, 0, 1));                     // order 0

    CHECK_EQ(stack.getValue(), 1);

    // Insert a disabled layer at priority -1, pushing the override down.
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, -1, 100, false));                // order 0

    CHECK_EQ(stack.getValue(), 1);                                   // disabled, so base stays override(1)
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Removing first enabled layer promotes next", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    INT idA = stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 10));                         // order 0
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 3));                     // order 1
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 2));                          // order 2

    CHECK_EQ(stack.getValue(), 32);                                  // 10 * 3 + 2

    stack.removeLayer(idA);
    CHECK_EQ(stack.getValue(), 5);                                   // 3 + 2
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Inserting an enabled layer before first-enabled", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 0, 5));                          // order 0 (first enabled)
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 3));                     // order 1

    CHECK_EQ(stack.getValue(), 15);

    // Insert at priority -1 => order 0. firstEnabledLayer must become 0.
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, -1, 2));                         // order 0

    // Correct: (2 + 5) * 3 = 21 (the new base is Add(2))
    // If firstEnabledLayer is stale at 1, recalc starts at 1 and reads
    // valueCache[0] (uninitialized/stale) as the base.
    CHECK_EQ(stack.getValue(), 21);
}

TEST_CASE_TEMPLATE("Basic Operations Toggleable: Removing a layer above first-enabled shifts it down", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, -1, 5));                         // order 0 (first enabled)
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Multiply, 0, 3));                     // order 1
    stack.addLayer(Test::makeLayer(
        BlendBasicOperations::Add, 1, 2));                          // order 2

    CHECK_EQ(stack.getValue(), 17);                                  // 5 * 3 + 2

    stack.removeLayer(0);                                            // first enabled shifts 0 -> 0 (still base)
    CHECK_EQ(stack.getValue(), 5);                                   // 3 + 2
}

// Inserting an ENABLED layer before first-enabled must update firstEnabledLayer
TEST_CASE_TEMPLATE("Basic Operations Toggleable: Inserting an enabled layer before first-enabled", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 5));   // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 3)); // order 1
    CHECK_EQ(stack.getValue(), 15);

    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -1, 2));  // order 0
    CHECK_EQ(stack.getValue(), 21);                                     // (2 + 5) * 3
}

// Base-layer override
TEST_CASE_TEMPLATE("Basic Operations Toggleable: Base layer is an override", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Override, 0, 5));
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 0, 3));
    CHECK_EQ(stack.getValue(), 8);

    stack[0].setValue(100);
    CHECK_EQ(stack.getValue(), 103);
}

// Removing first-enabled layer while a disabled layer is above it
TEST_CASE_TEMPLATE("Basic Operations Toggleable: Removing first-enabled with disabled layer above", Test, TEST_PARAM_LIST)
{
    Test::StackType stack;
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, -1, 5));     // order 0
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Multiply, 0, 3)); // order 1
    stack.addLayer(Test::makeLayer(BlendBasicOperations::Add, 1, 2));      // order 2
    CHECK_EQ(stack.getValue(), 17);                                        // 5 * 3 + 2

    stack[0].setEnabled(false);                                            // first enabled = 1
    CHECK_EQ(stack.getValue(), 5);                                         // 3 + 2 (Multiply(3) is base)

    stack.removeLayer(0);
    CHECK_EQ(stack.getValue(), 5);                                         // 3 + 2
}

} // namespace Test::BasicOperations::Toggleable



namespace Test::BasicOperations::Blendable
{

using BlendStackT = StackBasicOperationsBlendable<int, LayerMonoBlendable>;
using BlendLayerT = LayerMonoBlendable<int, BlendBasicOperations, BlendStackT>;

TEST_CASE("Blendable: Default factor 1.0 behaves like normal stack")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 1)));
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 2)));
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Multiply, 0, 3)));

    CHECK_EQ(stack.getValue(), 9);                                   // (1 + 2) * 3
}

TEST_CASE("Blendable: Base layer with factor 0.0 yields zero")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 10), 0.0f));

    CHECK_EQ(stack.getValue(), 0);                                   // 0 → lerp(0, 10, 0)
}

TEST_CASE("Blendable: Base layer with factor 0.5 halves the value")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 10), 0.5f));

    CHECK_EQ(stack.getValue(), 5);                                   // lerp(0, 10, 0.5)
}

TEST_CASE("Blendable: Non-base Add with factor 0.0 is a no-op")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 5)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 100), 0.0f));                  // order 1

    CHECK_EQ(stack.getValue(), 5);                                   // lerp(5, 105, 0) = 5
}

TEST_CASE("Blendable: Non-base Add with factor 0.5 adds half")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 4)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 10), 0.5f));                   // order 1

    CHECK_EQ(stack.getValue(), 9);                                   // lerp(4, 14, 0.5)
}

TEST_CASE("Blendable: Non-base Override with factor 0.5 averages")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 2)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 10), 0.5f));              // order 1

    CHECK_EQ(stack.getValue(), 6);                                   // lerp(2, 10, 0.5)
}

TEST_CASE("Blendable: Changing blend factor recalculates")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 4)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 10), 0.0f));                   // order 1

    CHECK_EQ(stack.getValue(), 4);

    stack[1].setBlendFactor(0.5f);
    CHECK_EQ(stack.getValue(), 9);

    stack[1].setBlendFactor(1.0f);
    CHECK_EQ(stack.getValue(), 14);
}

TEST_CASE("Blendable: Blend factor change on base layer")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 10), 0.5f));
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 3), 1.0f));

    CHECK_EQ(stack.getValue(), 8);                                   // lerp(0,10,0.5) + 3

    stack[0].setBlendFactor(1.0f);
    CHECK_EQ(stack.getValue(), 13);                                  // 10 + 3
}

TEST_CASE("Blendable: Blend factor change on masked override has no visible effect until unmasked")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 5)));                     // order 0 (lower)
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 10)));                    // order 1 (top)
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 2)));                          // order 2

    CHECK_EQ(stack.getValue(), 12);

    stack[0].setBlendFactor(0.0f);                                   // masked, no visible change
    CHECK_EQ(stack.getValue(), 12);

    stack.removeLayer(1);                                            // top override gone
    CHECK_EQ(stack.getValue(), 2);                                   // lerp(0, 5, 0) + 2
}

TEST_CASE("Blendable: Disabled layer skips blending entirely")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 4)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 10), 0.5f));                   // order 1

    CHECK_EQ(stack.getValue(), 9);

    stack[1].setEnabled(false);
    CHECK_EQ(stack.getValue(), 4);                                   // not 4 + 10*0.5

    stack[1].setEnabled(true);
    CHECK_EQ(stack.getValue(), 9);
}

TEST_CASE("Blendable: Disabling the top override recomputes top override index")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 5)));                     // order 0
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 100)));                   // order 1 (top)
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 3)));                          // order 2

    CHECK_EQ(stack.getValue(), 103);

    stack[1].setEnabled(false);                                      // top disabled
    CHECK_EQ(stack.getValue(), 8);                                   // 5 + 3

    stack[1].setEnabled(true);
    CHECK_EQ(stack.getValue(), 103);
}

TEST_CASE("Basic Operations Blendable: Lowering top override blend factor unmasks lower override")
{
    BlendStackT stack;
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 5)));                     // order 0 (lower override)
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Add, 0, 3)));                          // order 1
    stack.addLayer(BlendLayerT(LayerMono<int, BlendBasicOperations, BlendStackT>(
        BlendBasicOperations::Override, 0, 100)));                   // order 2 (top override)

    CHECK_EQ(stack.getValue(), 100);

    // Lower top's blend factor: it's no longer a full-strength barrier,
    // so the lower override at order 0 becomes the effective base.
    stack[2].setBlendFactor(0.5f);

    // Correct: base = lerp(0, 5, 1) = 5; add 3 => 8; then lerp(8, 100, 0.5) = 54
    CHECK_EQ(stack.getValue(), 54);
}

} // namespace Test::BasicOperations::Blendable