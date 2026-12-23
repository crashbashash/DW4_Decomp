-- aim_e_minotaru.lua
-- Runs when a Minotarumon's sequence asks where it is to walk ('WPos'). Picks the nearest of four fixed points, where
-- start.lua puts the four pots (g_dpot 0 to 3), and makes it the place to walk to.

-- There is no '== 1' here, and in Lua 4 the answer 0 counts as true too, so the condition always holds.
if be:MDLisCallName("WPos") then
    -- Four points; the list holds x, y and z of each, one after another.
    local local_0 = 4
    local list = {105, 10, -45, 105, 10, 45, -105, 10, -485, -15, 10, -485}
    -- local_2 is the smallest squared distance so far, local_3 the number of that point (1 to 4); local_4 is not
    -- used.
    local local_2
    local local_3
    local local_4
    for i = 1, local_0 do
        -- Where x, y and z of point i stand in the list.
        local local_8 = (i + -1) * 3 + 1
        local local_9 = (i + -1) * 3 + 2
        local local_10 = (i + -1) * 3 + 3
        local distanceSquare = be:MDLgetKyoriSquare(list[local_8], list[local_9], list[local_10])
        if i == 1 or distanceSquare < local_2 then
            local_2 = distanceSquare
            local_3 = i
        end
    end
    -- The same for the nearest point, which becomes the place to walk to.
    local local_5 = (local_3 + -1) * 3 + 1
    local local_6 = (local_3 + -1) * 3 + 2
    local local_7 = (local_3 + -1) * 3 + 3
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
