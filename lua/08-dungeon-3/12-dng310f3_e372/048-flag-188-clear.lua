-- matt06.lua
-- Runs when a player enters or leaves the area. When all players are in it, moving cell 0 is released and flag 188
-- (the cell is on its far side) is on, slides the cell back to its starting side with everybody frozen, and clears
-- the flag. The invisible wall safewall1 is passable only while all players are inside.
if be:MATisAllPlayer() == 1 then
    -- matt04.lua sets g_cellMovable to 1 when nobody is left in its area. matt05.lua makes the trip the other way and
    -- sets flag 188.
    if g_cellMovable == 1 and be:FLGisOn(188) == 1 then
        be:DMsetSD("ENEMY", nil, -1, "ONFREEZE")
        be:DMsetSD("PLAYER", nil, -1, "ONFREEZE")
        -- Switched on is the cell's starting side: start.lua puts it there with SQ_SILENTON while flag 188 is off.
        be:DMsetSD("MODELCTRL", "g_d3movecell2", 0, "SQ_SWON")
        be:DMsetSD("MODELCTRL", "g_d3movecell2w", 0, "SQ_SWON")
        -- Waits until the slide has begun, then until it is over.
        be:DMchkSD("MODELCTRL", "g_d3movecell2", 0, "ISSEQNAME", "SQ_SWON", "==0")
        be:DMchkSD("MODELCTRL", "g_d3movecell2", 0, "ISSEQNAME", "SQ_SWON", "!=0")
        -- The camera shakes as the cell stops. What the single numbers stand for is not known.
        be:DMsetSD("CAMERA", nil, -1, "SHAKE", "37/F<0.3>/F<3.0>/F<9.0>")
        -- The cell can now be entered and left on the left; the right side is closed.
        be:DMsetSD("HITLANDMODEL", "cell01left", 0, "OFFHIT")
        be:DMsetSD("HITLANDMODEL", "cell01right", 0, "ONHIT")
        be:DMsetSD("ENEMY", nil, -1, "OFFREEZE")
        be:DMsetSD("PLAYER", nil, -1, "OFFREEZE")
        be:DMrun()
        be:FLGset(188, 0)
        -- No further trip until matt04.lua releases the cell again.
        g_cellMovable = 0
    end
    -- Where this safety wall stands is not known; it is solid as soon as one player is missing.
    be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
else
    be:sd("HITLANDMODEL", "safewall1", 0, "ONHIT")
end
