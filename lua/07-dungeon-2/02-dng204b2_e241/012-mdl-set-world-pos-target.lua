-- aim_e_minotaru.lua
-- When Minotarumon's model asks for a place to go, picks the nearest of eight fixed points and sets it as his target.
-- The points are exactly the places where start.lua puts the eight g_dpot objects. Why he walks to them is not known.

-- WPos is the word with which a sequence asks where to walk to. The answer is not compared with 1; in Lua 4 a 0
-- counts as true as well.
if be:MDLisCallName("WPos") then
    local local_0 = 8
    -- Eight points, three numbers each (x, y, z): the places of g_dpot 0 to 7, in that order.
    local list = {-525, 10, -585, -115, 10, -585, -205, 10, -175, -365, 10, 295, -195, 10, 295, -365, 10, 465, -195, 10, 465, 5, 10, 505}
    -- local_2 is the smallest squared distance so far, local_3 the number of that point (1 to 8). local_4 is never
    -- used.
    local local_2
    local local_3
    local local_4
    for i = 1, local_0 do
        -- local_8 to local_10 are where x, y and z of point i stand in the list.
        local local_8 = (i + -1) * 3 + 1
        local local_9 = (i + -1) * 3 + 2
        local local_10 = (i + -1) * 3 + 3
        local distanceSquare = be:MDLgetKyoriSquare(list[local_8], list[local_9], list[local_10])
        if i == 1 or distanceSquare < local_2 then
            local_2 = distanceSquare
            local_3 = i
        end
    end
    -- The same three places in the list, now for the nearest point; it becomes his target.
    local local_5 = (local_3 + -1) * 3 + 1
    local local_6 = (local_3 + -1) * 3 + 2
    local local_7 = (local_3 + -1) * 3 + 3
    be:MDLsetWorldPosTarget(list[local_5], list[local_6], list[local_7])
end
