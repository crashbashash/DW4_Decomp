-- aim_e_minotaru.lua
-- Tells a Minotarumon where to walk: when its sequence calls with "WPos", the nearest of six fixed points becomes its
-- target. The points are the places of the six g_dpot objects that the start script puts out. Why it goes to them,
-- and which sequence calls this, is not shown here.

-- The function answers 1 or 0, and in Lua 4 a 0 counts as true too, so this test does not keep other calls out.
if be:MDLisCallName("WPos") then
    local local_0 = 6
    -- x, y, z of the six points, one after another: the same places as g_dpot 0 to 5 in the start script.
    local list = {-45, 40, 75, 45, 40, 75, 195, 40, 115, 285, 40, 115, -285, 40, -285, -195, 40, -285}
    local local_2
    local local_3
    local local_4
    -- Finds the nearest point. local_2 keeps the smallest squared distance so far, local_3 the number of that point.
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
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
