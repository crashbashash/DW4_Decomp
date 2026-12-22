-- hit_g_dbutton1.lua
-- When button 0 of the g_dbutton1 kind is hit, starts a scene that waits until the button is in its resting sequence
-- and then plays its SQ_SWHIT sequence. Other copies of the button do not react.
if be:MDLgetRamNo() == 0 then
    be:DMchkSD("MODELCTRL", "g_dbutton1", 0, "ISSEQNAME", "SQ_WAIT", "!=1")
    be:DMsetSD("MODELCTRL", "g_dbutton1", 0, "SQ_SWHIT")
    be:DMrun()
end
