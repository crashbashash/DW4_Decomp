-- aim_n_digilff.lua
-- Picks the next of a few fixed walking targets for the person n_digilff when the model asks for a world position;
-- the model's HP serves as the number of the current point, moving one up or down, at random between the ends.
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
    local list = {130, 20, 60}
    local list2 = {10, 10, 10}
    local list3 = {-35, -35, -10}
    local local_6 = 1
    local list4 = {2}
    local list5 = {1, 4}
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
