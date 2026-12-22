-- gene00_02.lua
-- Runs when enemy groups 0 and 2 are finished: the first call is only remembered, the second plays the switch-on
-- sequence of moving box 0 (g_mvbox1z04) and then makes the invisible wall there passable.
if g_lFLG00 ~= 1 then
    g_lFLG00 = 1
else
    be:sd("MODELCTRL", "g_mvbox1z04", 0, "SQ_SWON1")
    be:DMchkSD("MODELCTRL", "g_mvbox1z04", 0, "ISSEQNAME", "SQ_SWON1", "==0")
    be:DMchkSD("MODELCTRL", "g_mvbox1z04", 0, "ISSEQNAME", "SQ_SWON1", "!=0")
    be:DMsetSD("HITLANDMODEL", "hitmvbox1z040", 0, "OFFHIT")
    be:DMrun()
end
