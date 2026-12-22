-- matt04.lua
-- When all players stand in the area and the moving cell is ready, plays a scene that moves the cell with players and
-- enemies frozen, shakes the camera and swaps the invisible walls at its two sides. Sets flag 148, which records that
-- the cell has been moved.
if be:MATisAllPlayer() == 1 and g_cellMovable == 1 and be:FLGisOn(148) ~= 1 then
    be:DMsetSD("ENEMY", nil, -1, "ONFREEZE")
    be:DMsetSD("PLAYER", nil, -1, "ONFREEZE")
    be:DMsetSD("MODELCTRL", "g_d3movecell1", 0, "SQ_SWON")
    be:DMsetSD("MODELCTRL", "g_d3movecell1w", 0, "SQ_SWON")
    be:DMchkSD("MODELCTRL", "g_d3movecell1", 0, "ISSEQNAME", "SQ_SWON", "==0")
    be:DMchkSD("MODELCTRL", "g_d3movecell1", 0, "ISSEQNAME", "SQ_SWON", "!=0")
    be:DMsetSD("CAMERA", nil, -1, "SHAKE", "37/F<0.3>/F<3.0>/F<9.0>")
    be:DMsetSD("HITLANDMODEL", "cell01left", 0, "OFFHIT")
    be:DMsetSD("HITLANDMODEL", "cell01right", 0, "ONHIT")
    be:DMsetSD("ENEMY", nil, -1, "OFFREEZE")
    be:DMsetSD("PLAYER", nil, -1, "OFFREEZE")
    be:DMrun()
    be:FLGset(148, 1)
    g_cellMovable = 0
end
