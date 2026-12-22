-- aim_n_agumon.lua
-- Lets the two Agumon of the lobby wander: when the model asks for its next place to walk to, picks the waypoint
-- before or after the current one at random. Each copy has four waypoints of its own; the model's HP serves as the
-- waypoint number.
local addHp = function()
    be:MDLaddHp(1)
end
local addHp2 = function()
    local random = be:SYSgetRandom(2)
    if random == 0 then
        be:MDLaddHp(1)
    else
        be:MDLaddHp(-1)
    end
end
local addHp3 = function()
    be:MDLaddHp(-1)
end
if be:MDLisCallName("WPos") then
    local list = {-220, -190, -90, -90, 30, 76, 66, -31}
    local list2 = {40, 40, 40, 40, 40, 40, 40, 40}
    local list3 = {-190, -190, -90, -50, -280, -304, -387, -387}
    local local_6 = 2
    local list4 = {0, 1}
    local list5 = {1, 5, 9}
    local local_9
    for i = 1, local_6 do
        local ramNo = be:MDLgetRamNo()
        if list4[i] == ramNo then
            local local_14 = list5[i]
            local local_15 = list5[i + 1] + -1
            if be:MDLgetHp() == 100 then
                be:MDLaddHp(local_14 + -100)
            end
            if be:MDLgetHp() == local_14 then
                addHp()
            elseif be:MDLgetHp() == local_15 then
                addHp3()
            else
                addHp2()
            end
            local hp = be:MDLgetHp()
            be:MDLsetWorldPosTarget(list[hp], list2[hp], list3[hp])
            break
        end
    end
end
