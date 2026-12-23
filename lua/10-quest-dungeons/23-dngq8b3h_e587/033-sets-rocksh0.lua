-- shp_e_mecha5.lua
-- Remembers for copies 0 to 3 of the enemy e_mecha5 whether its shield is on, in g_Rocksh0 to g_Rocksh3 (1 on, 0
-- off). Its own sequences call this when the shield goes on or off and when it appears. hit_e_mecha5.lua asks for the
-- value, as a shielded one reacts differently to hits.

-- On the first call in this stage the four globals do not exist yet: all shields count as off.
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
local ramNo = be:MDLgetRamNo()
-- Called from the sequence SQ_SWON: the shield is on.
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
-- Called from SQ_SWOF, SQ_DMGOF and when the enemy appears (SQ_ENTR, SQ_NENTR): no shield.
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
