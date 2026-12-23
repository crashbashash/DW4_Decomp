-- aim_e_minotaru.lua
-- Called by a Minotaurmon's sequence when the enemy asks where to walk to (call name WPos). Of two fixed points in
-- the stage it gives the one nearer to the enemy. What stands at these points, why it walks there and which sequence
-- asks are not known.

-- The answer is 1 or 0, and in Lua 4 both count as true, so this part runs for any call name.
if be:MDLisCallName("WPos") then
    local local_0 = 2
    -- Two points, each as x, y, z; local_0 is how many there are.
    local list = {-345, 40, -405, -255, 40, -405}
    local local_2
    local local_3
    local local_4
    -- Looks for the nearest point: local_2 keeps the smallest squared distance, local_3 the number of its point.
    for i = 1, local_0 do
        local local_8 = (i + -1) * 3 + 1
        local local_9 = (i + -1) * 3 + 2
        local local_10 = (i + -1) * 3 + 3
        local distanceSquare = be:MDLgetKyoriSquare(list[local_8], list[local_9], list[local_10])
        if i == 1 or distanceSquare < local_2 then
            local_2 = distanceSquare
            local_3 = i
        end
    end
    local local_5 = (local_3 + -1) * 3 + 1
    local local_6 = (local_3 + -1) * 3 + 2
    local local_7 = (local_3 + -1) * 3 + 3
    -- The chosen point becomes the place the enemy walks to.
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
