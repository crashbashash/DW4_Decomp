-- n_digilfm_01.lua
-- Developers' font test, run by talking to the Digi-Elf n_digilfm number 1. The player picks the normal or the
-- minimum letter size and then turns twelve sample pages with a button: Latin letters and digits, hiragana, katakana,
-- signs and kanji, and a closing thanks for checking. The third choice ends the talk.
funcOpenMessage("talk", "n_digilfm", "デジルフ")
mswk80038 = "TALKFONT02/font00/I<60>"
funcOneMessage(mswk80038)
mswk80039 = "TALKFONT02/font01/I<61>"
mswk80041 = "TALKFONT02/font02/I<62>"
mswk80046 = "TALKFONT02/font03/I<63>"
-- The sample pages in the normal size (STWINFONT02).
mswk80042 = "STWINFONT02/font000/I<64>"
mswk80043 = "STWINFONT02/font000/I<65>"
mswk80044 = "STWINFONT02/font000/I<66>"
mswk80045 = "STWINFONT02/font000/I<67>"
mswk80084 = "STWINFONT02/font000/I<68>"
mswk80085 = "STWINFONT02/font000/I<69>"
mswk80086 = "STWINFONT02/font000/I<70>"
mswk80087 = "STWINFONT02/font000/I<71>"
mswk80208 = "STWINFONT02/font000/I<72>"
mswk80209 = "STWINFONT02/font000/I<73>"
mswk80210 = "STWINFONT02/font000/I<74>"
mswk80211 = "STWINFONT02/font000/I<75>"
-- The same first seven pages for the minimum size (STWINFONT04); its eighth page has a text of its own with more
-- kanji.
mswk80088 = "STWINFONT04/font000/I<64>"
mswk80089 = "STWINFONT04/font000/I<65>"
mswk80090 = "STWINFONT04/font000/I<66>"
mswk80091 = "STWINFONT04/font000/I<67>"
mswk80092 = "STWINFONT04/font000/I<68>"
mswk80093 = "STWINFONT04/font000/I<69>"
mswk80094 = "STWINFONT04/font000/I<70>"
mswk80095 = "STWINFONT04/font000/I<76>"
-- The last four pages of the second choice: the same texts and the same normal window as in the first choice.
mswk80212 = "STWINFONT02/font000/I<72>"
mswk80213 = "STWINFONT02/font000/I<73>"
mswk80214 = "STWINFONT02/font000/I<74>"
mswk80215 = "STWINFONT02/font000/I<75>"
funcChoiceMessage(mswk80039, mswk80041, mswk80046)
be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
-- First choice: all twelve pages in the normal size.
be:DMcase(0)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "demo")
-- SQ_BHLFOUT30 makes the picture half dark within 30 frames, as a background for the pages.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "STWINFONT02/font000/LEFT")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFOUT30", "!=0")
-- Each page goes the same way: set the text, show it, wait for a button (i_messky), hide it.
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80042)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80043)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80044)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80045)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80084)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80085)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80086)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80087)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
-- Pages nine to eleven: kanji, on the first two with gaps between them, on the third without.
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80208)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80209)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80210)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
-- Last page: thanks for helping with the check.
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80211)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
-- The picture gets light again; the players' displays come back and players and enemies may act.
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "!=0")
-- Second choice: eight pages in the minimum size, then four in the normal one.
be:DMcase(1)
funcCloseMessage("talk", "n_digilfm", "デジルフ", 1, "demo")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_BHLFOUT30")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISRUN", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "ALIGN", "STWINFONT04/font000/LEFT")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BHLFOUT30", "!=0")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80088)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80089)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80090)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80091)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80092)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80093)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80094)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80095)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT04/font000/CLR")
-- From here on the normal window again. Why these four pages have no small version is not known.
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80212)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80213)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80214)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("TEXTCTL", nil, -1, "TEXTSET", mswk80215)
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/SET")
be:DMsetSD("SELECTCTRL", "i_messky", g_messPlayerNo, "GENERATE")
be:DMchkSD("SELECTCTRL", "i_messky", g_messPlayerNo, "ISEND", "==0")
be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "STWINFONT02/font000/CLR")
be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "SQ_BLIN30")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "==0")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN01/SET")
be:DMsetSD("LAYERCTL", nil, -1, "SWITCH", "WN00/SET")
be:DMsetSD("PLAYER", nil, -1, "ONCTRL")
be:DMsetSD("ENEMY", nil, -1, "ONCTRL")
be:DMchkSD("MODELCTRL", "i_fadewn01", 0, "ISSEQNAME", "SQ_BLIN30", "!=0")
-- Third choice: does not want to see the letters, the talk ends.
be:DMcase(2)
funcCloseMessage("talk", "n_digilfm", "デジルフ")
be:DMswtEnd()
be:DMrun()
