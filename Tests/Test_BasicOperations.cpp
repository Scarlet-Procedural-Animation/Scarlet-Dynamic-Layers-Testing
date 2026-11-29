#include "StackBasicOperations.h"
#include "LayerMono.h"

#include "doctest.h"

using namespace DynamicLayers;

using StackT = StackBasicOperations<int, LayerMono>;
using LayerT = LayerMono<int, BlendBasicOperations, StackT>;

TEST_CASE("Basic Operations: Zero value for emtpy stack")
{
    StackT stack;
    CHECK_EQ(stack.getValue(), 0);
}

TEST_CASE("Basic Operations: Single override layer case is correct")
{
    StackT stack;
    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1));

    CHECK_EQ(stack.getValue(), 1);
}

TEST_CASE("Basic Operations: Any base layer is override")
{
    SUBCASE("Add")
    {
        StackT stack;
        stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1));

        CHECK_EQ(stack.getValue(), 1);
    }

    SUBCASE("Multiply")
    {
        StackT stack;
        stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 1));

        CHECK_EQ(stack.getValue(), 1);
    }
}

TEST_CASE("Basic Operations: Multiple layers, first override")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
}

TEST_CASE("Basic Operations: Multiple layers, multiple overrides")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 2)); // 2
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 2 + 1 = 3
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
}

TEST_CASE("Basic Operations: Recalculate after add layer - last")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE("Basic Operations: Recalculate after add layer - last, override")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 2

    CHECK_EQ(stack.getValue(), 1);
}

TEST_CASE("Basic Operations: Recalculate after add layer - insert")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(LayerT(BlendBasicOperations::Add, 1, 3)); // 1 -> 1 + 3 = 4 -> 4 + 1 = 5

    CHECK_EQ(stack.getValue(), 5);
}

TEST_CASE("Basic Operations: Recalculate after add layer - insert, override")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(LayerT(BlendBasicOperations::Override, 1, 3)); // 3 -> 3 + 1 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE("Basic Operations: Recalculate after add layer - insert multiple")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 2, 1)); // 1 + 1 = 2

    CHECK_EQ(stack.getValue(), 2);

    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 1, 5));
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 3)); // 1 -> 1 + 3 = 4 -> 4 * 5 = 20 -> 20 + 1 = 21

    CHECK_EQ(stack.getValue(), 21);
}

TEST_CASE("Basic Operations: Recalculate after remove layer")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);

    stack.removeLayer(2); // 1 -> 1 + 1 = 2 -> 2 + 1 = 3 -> 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
}

TEST_CASE("Basic Operations: Recalculate after remove layer, override")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 2)); // 2
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 2 + 1 = 3
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 3 * 2 = 6

    CHECK_EQ(stack.getValue(), 6);
    
    stack.removeLayer(3); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 1 = 5 -> 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
}

TEST_CASE("Basic Operations: Recalculate after remove layer - multiple")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);

    stack.removeLayer(2); // 1 -> 1 + 1 = 2 -> 2 + 1 = 3 -> 3 * 2 = 6
    stack.removeLayer(1); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4

    CHECK_EQ(stack.getValue(), 4);
}

TEST_CASE("Basic Operations: Recalculate after value changed")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
    
    stack[3].setValue(2); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 2 = 6 -> 6 * 2 = 12

    CHECK_EQ(stack.getValue(), 12);
}

TEST_CASE("Basic Operations: Recalculate after multiple values changed")
{
    StackT stack;

    stack.addLayer(LayerT(BlendBasicOperations::Override, 0, 1)); // 1
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 1 + 1 = 2
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 2 * 2 = 4
    stack.addLayer(LayerT(BlendBasicOperations::Add, 0, 1)); // 4 + 1 = 5
    stack.addLayer(LayerT(BlendBasicOperations::Multiply, 0, 2)); // 5 * 2 = 10

    CHECK_EQ(stack.getValue(), 10);
    
    stack[3].setValue(2); // 1 -> 1 + 1 = 2 -> 2 * 2 = 4 -> 4 + 2 = 6 -> 6 * 2 = 12
    stack[2].setValue(4); // 1 -> 1 + 1 = 2 -> 2 * 4 = 8 -> 8 + 2 = 10 -> 10 * 2 = 20

    CHECK_EQ(stack.getValue(), 20);
}