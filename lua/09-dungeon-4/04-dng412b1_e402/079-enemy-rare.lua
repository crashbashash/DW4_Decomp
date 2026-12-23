-- hck_e_rare.lua
-- Helper of the enemy e_rare, called by its sequences with one of three words. 'chack' decides whether it may fire:
-- at most three of its shots exist at a time. 'live' notes that its shield is on and its HP at that moment, 'set'
-- clears both. The HP is kept for hit_e_rare.lua, which compares later hits with it. Up to eight copies are told
-- apart.

-- Creates the variables on the first call: g_HP0 to g_HP7 for the stored HP, g_shield0 to g_shield7 for the shield (1
-- is on), one for each copy.
if not g_HP0 then
    g_HP0 = 0
end
if not g_HP1 then
    g_HP1 = 0
end
if not g_HP2 then
    g_HP2 = 0
end
if not g_HP3 then
    g_HP3 = 0
end
if not g_HP4 then
    g_HP4 = 0
end
if not g_HP5 then
    g_HP5 = 0
end
if not g_HP6 then
    g_HP6 = 0
end
if not g_HP7 then
    g_HP7 = 0
end
if not g_shield0 then
    g_shield0 = 0
end
if not g_shield1 then
    g_shield1 = 0
end
if not g_shield2 then
    g_shield2 = 0
end
if not g_shield3 then
    g_shield3 = 0
end
if not g_shield4 then
    g_shield4 = 0
end
if not g_shield5 then
    g_shield5 = 0
end
if not g_shield6 then
    g_shield6 = 0
end
if not g_shield7 then
    g_shield7 = 0
end
local ramNo = be:MDLgetRamNo()
-- Called from SQ_FIRE, before it shoots. The shots x_028eblst01a are counted for all e_rare together.
if be:MDLisCallName("chack") == 1 then
    if be:MDLisLive("x_028eblst01a", 0) == 1 and be:MDLisLive("x_028eblst01a", 1) == 1 and be:MDLisLive("x_028eblst01a", 2) == 1 then
        -- Three shots are still there: it stands and waits instead of firing.
        be:sd("MODELCTRL", "e_rare", ramNo, "SQ_WAIT", 0)
    else
        be:sd("MODELCTRL", "e_rare", ramNo, "SQ_FIRE1", 0)
    end
-- Called from SQ_SWON, when the shield goes on: keeps the present HP. In hit_e_rare.lua a loss of 30% of the maximum
-- below a stored value brings its 'call' reaction.
elseif be:MDLisCallName("live") == 1 then
    if ramNo == 0 then
        g_HP0 = be:MDLgetHp()
        g_shield0 = 1
    elseif ramNo == 1 then
        g_HP1 = be:MDLgetHp()
        g_shield1 = 1
    elseif ramNo == 2 then
        g_HP2 = be:MDLgetHp()
        g_shield2 = 1
    elseif ramNo == 3 then
        g_HP3 = be:MDLgetHp()
        g_shield3 = 1
    elseif ramNo == 4 then
        g_HP4 = be:MDLgetHp()
        g_shield4 = 1
    elseif ramNo == 5 then
        g_HP5 = be:MDLgetHp()
        g_shield5 = 1
    elseif ramNo == 6 then
        g_HP6 = be:MDLgetHp()
        g_shield6 = 1
    elseif ramNo == 7 then
        g_HP7 = be:MDLgetHp()
        g_shield7 = 1
    end
-- Called when it enters (SQ_ENTR), at its 'call' reactions (SQ_SCALL, SQ_MCALL, SQ_LCALL) and when the shield goes
-- off (SQ_SWOF): shield off, stored HP cleared.
elseif be:MDLisCallName("set") == 1 then
    if ramNo == 0 then
        g_HP0 = 0
        g_shield0 = 0
    elseif ramNo == 1 then
        g_HP1 = 0
        g_shield1 = 0
    elseif ramNo == 2 then
        g_HP2 = 0
        g_shield2 = 0
    elseif ramNo == 3 then
        g_HP3 = 0
        g_shield3 = 0
    elseif ramNo == 4 then
        g_HP4 = 0
        g_shield4 = 0
    elseif ramNo == 5 then
        g_HP5 = 0
        g_shield5 = 0
    elseif ramNo == 6 then
        g_HP6 = 0
        g_shield6 = 0
    elseif ramNo == 7 then
        g_HP7 = 0
        g_shield7 = 0
    end
end
