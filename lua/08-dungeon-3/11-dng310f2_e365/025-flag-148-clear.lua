-- matg09.lua
-- Runs when a player enters or leaves the area. With all players in it, moves the moving cell back to where it stood
-- before matt04.lua moved it, and clears flag 148 (cell moved). If anybody is in it, also takes enemy group 11 away
-- and starts group 9, unless flag 139 (group 9 finished) is on.

-- g_cellMovable is set by matt03.lua once nobody is in that script's area. Flag 148: the cell was moved by
-- matt04.lua.
if be:MATisAllPlayer() == 1 and g_cellMovable == 1 and be:FLGisOn(148) == 1 then
    -- Scene: players and enemies are frozen while the cell and its second model g_d3movecell1w move back.
    be:DMsetSD("ENEMY", nil, -1, "ONFREEZE")
    be:DMsetSD("PLAYER", nil, -1, "ONFREEZE")
    be:DMsetSD("MODELCTRL", "g_d3movecell1", 0, "SQ_SWOF")
    be:DMsetSD("MODELCTRL", "g_d3movecell1w", 0, "SQ_SWOF")
    -- Wait until the movement has begun, then until it is over.
    be:DMchkSD("MODELCTRL", "g_d3movecell1", 0, "ISSEQNAME", "SQ_SWOF", "==0")
    be:DMchkSD("MODELCTRL", "g_d3movecell1", 0, "ISSEQNAME", "SQ_SWOF", "!=0")
    -- The camera shakes as the cell stops. What the single numbers stand for is not known.
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "73/F<0.3>/F<3.0>/F<9.0>")
    -- The invisible walls change over: the left one is solid again, the right one can be passed.
    be:DMsetSD("HITLANDMODEL", "cell01left", 0, "ONHIT")
    be:DMsetSD("HITLANDMODEL", "cell01right", 0, "OFFHIT")
    be:DMsetSD("ENEMY", nil, -1, "OFFREEZE")
    be:DMsetSD("PLAYER", nil, -1, "OFFREEZE")
    be:DMrun()
    -- The cell is back, so start.lua no longer puts it in its moved place on the next visit.
    be:FLGset(148, 0)
    -- No new movement until matt03.lua marks the cell as ready again.
    g_cellMovable = 0
end
if be:MATisPlayer() == 1 then
    -- Group 11 belongs to the area of matg11.lua. Its living enemies vanish and count as still to come; the reason is
    -- not stated.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    -- Flag 139 is set by gene09.lua when group 9 is finished, so a beaten group does not come again.
    if be:FLGisOn(139) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
end
