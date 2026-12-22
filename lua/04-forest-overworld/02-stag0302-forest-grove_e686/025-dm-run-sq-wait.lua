-- demo00.lua
-- Scene run by the guard Gekomon's talk when he lets the players pass: closes the talk, takes away the invisible wall
-- beside him, plays his movement and then gives control back.
funcCloseMessage("talk", "n_gekoa", "ばんぺいゲコモン", 0, "demo")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:sd("HITLANDMODEL", "hitgekoaz03", 0, "OFFHIT")
be:DMsetSD("PLAYER", nil, -1, "SQ_WAIT")
be:sd("ENEMY", nil, -1, "OFCTRL")
be:sd("PLAYER", nil, -1, "OFCTRL")
be:DMchkSD("MODELCTRL", "n_gekoa", 0, "ISSEQNAME", "SQ_WAIT", "==0")
be:DMsetSD("MODELCTRL", "n_gekoa", 0, "MOVETRANS", "V<-570,50,-390>/V<0,90,0>")
be:DMsetSD("MODELCTRL", "n_gekoa", 0, "SQ_DEMO0302", 30)
be:DMchkSD("MODELCTRL", "n_gekoa", 0, "ISSEQNAME", "SQ_DEMO0302B", "==0")
be:DMchkSD("MODELCTRL", "n_gekoa", 0, "ISSEQNAME", "SQ_DEMO0302B", "!=0")
be:DMsetSD("MODELCTRL", nil, -1, "ONCTRL")
be:DMrun()
