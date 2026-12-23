-- hit_g_dbutton1.lua
-- Called from the floor button's switch-on sequence SQ_SWON, for button 0, the only one here. The button is a trap: a
-- scene waits until it is back in its waiting sequence and then plays SQ_SWHIT, a hit box of 150 by 150 around the
-- button (kind 70112). It sets no flag and opens no door. matt09.lua makes the button ready again once nobody is left
-- in its area.
if be:MDLgetRamNo() == 0 then
    -- Waits as long as the button is not in SQ_WAIT. The script is called while SQ_SWON still plays, so SQ_SWHIT
    -- comes only after that sequence has ended.
    be:DMchkSD("MODELCTRL", "g_dbutton1", 0, "ISSEQNAME", "SQ_WAIT", "!=1")
    be:DMsetSD("MODELCTRL", "g_dbutton1", 0, "SQ_SWHIT")
    be:DMrun()
end
