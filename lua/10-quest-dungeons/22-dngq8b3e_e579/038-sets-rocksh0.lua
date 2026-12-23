-- shp_e_mecha5.lua
-- Remembers for each of the enemies e_mecha5 number 0 to 3 whether its shield is on, in g_Rocksh0 to g_Rocksh3. The
-- enemy's sequences call it: 'swon' when the shield goes on, 'swof' when it appears or the shield goes off. The
-- script for hits on e_mecha5 reads the marks and lets a shielded one react differently.

-- The first call in this stay sets all four marks to off.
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
-- Called from SQ_SWON: the shield of this copy is on. Whoever hits it now is stunned.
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
-- Called from SQ_SWOF, SQ_DMGOF and the entrance sequences: the shield of this copy is off.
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
