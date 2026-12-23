-- shp_e_mecha5.lua
-- Notes for each copy of the boss e_mecha5 whether its shield is up, in g_Rocksh0 to g_Rocksh3 (1 up, 0 down). Its
-- sequences call this: SQ_SWON with 'swon', and SQ_SWOF, SQ_DMGOF and the entrance sequences with 'swof'.
-- hit_e_mecha5.lua reads the variable and lets the boss react differently to hits while it is 1.

-- The variables do not exist until the first call in this stay; they begin as 0, shield down.
if not g_Rocksh0 then
    g_Rocksh0 = 0
end
if not g_Rocksh1 then
    g_Rocksh1 = 0
end
if not g_Rocksh2 then
    g_Rocksh2 = 0
end
if not g_Rocksh3 then
    g_Rocksh3 = 0
end
-- Which copy of the boss called, counted from 0; each has its own variable.
local ramNo = be:MDLgetRamNo()
-- 'swon' comes from SQ_SWON: the shield goes up.
if be:MDLisCallName("swon") == 1 then
    if ramNo == 0 then
        g_Rocksh0 = 1
    elseif ramNo == 1 then
        g_Rocksh1 = 1
    elseif ramNo == 2 then
        g_Rocksh2 = 1
    elseif ramNo == 3 then
        g_Rocksh3 = 1
    end
-- 'swof' comes when the boss appears and when the shield goes down.
elseif be:MDLisCallName("swof") == 1 then
    if ramNo == 0 then
        g_Rocksh0 = 0
    elseif ramNo == 1 then
        g_Rocksh1 = 0
    elseif ramNo == 2 then
        g_Rocksh2 = 0
    elseif ramNo == 3 then
        g_Rocksh3 = 0
    end
end
