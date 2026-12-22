-- hit_g_dbutton1.lua
-- Runs when button 0 (g_dbutton1) is hit: starts a scene that waits until the button is in its waiting sequence and
-- then plays its hit sequence.
if be:MDLgetRamNo() == 0 then
    be:DMchkSD("MODELCTRL", "g_dbutton1", 0, "ISSEQNAME", "SQ_WAIT", "!=1")
    be:DMsetSD("MODELCTRL", "g_dbutton1", 0, "SQ_SWHIT")
    be:DMrun()
end
