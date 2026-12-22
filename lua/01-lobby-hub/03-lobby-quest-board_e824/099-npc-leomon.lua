-- n_leomon_00.lua
-- Leomon's talk in the lobby, chosen by chapter: Dry Land (flag 4, only with flag 82 on), Venom Jungle (flag 5),
-- Machine Pit (flag 6, before and after flag 83, Dungeon 4 cleared) and after flag 86 (main story cleared). The Dry
-- Land talk sets flag 335.
if be:FLGisOn(4) == 1 and be:FLGisOn(82) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10835 = "TALKFONT02/font00/I<484>"
        funcOneMessage(mswk10835)
        mswk10836 = "TALKFONT02/font00/I<485>"
        funcOneMessage(mswk10836)
        mswk10837 = "TALKFONT02/font00/I<486>"
        funcOneMessage(mswk10837)
        mswk10838 = "TALKFONT02/font00/I<487>"
        funcOneMessage(mswk10838)
        mswk10839 = "TALKFONT02/font00/I<488>"
        funcOneMessage(mswk10839)
        mswk10840 = "TALKFONT02/font00/I<489>"
        funcOneMessage(mswk10840)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
        be:FLGset(335, 1)
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(5) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10841 = "TALKFONT02/font00/I<490>"
        funcOneMessage(mswk10841)
        mswk10842 = "TALKFONT02/font00/I<491>"
        funcOneMessage(mswk10842)
        mswk10843 = "TALKFONT02/font00/I<492>"
        funcOneMessage(mswk10843)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(6) == 1 then
    if be:FLGisOn(83) == 0 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10844 = "TALKFONT02/font00/I<493>"
        funcOneMessage(mswk10844)
        mswk10845 = "TALKFONT02/font00/I<494>"
        funcOneMessage(mswk10845)
        mswk10846 = "TALKFONT02/font00/I<495>"
        funcOneMessage(mswk10846)
        mswk10847 = "TALKFONT02/font00/I<496>"
        funcOneMessage(mswk10847)
        mswk10848 = "TALKFONT02/font00/I<497>"
        funcOneMessage(mswk10848)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    elseif be:FLGisOn(83) == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10849 = "TALKFONT02/font00/I<498>"
        funcOneMessage(mswk10849)
        mswk10850 = "TALKFONT02/font00/I<499>"
        funcOneMessage(mswk10850)
        mswk10851 = "TALKFONT02/font00/I<500>"
        funcOneMessage(mswk10851)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    elseif be:FLGisOn(83) == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10852 = "TALKFONT02/font00/I<501>"
        funcOneMessage(mswk10852)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
elseif be:FLGisOn(86) == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_leomon", "レオモン")
        mswk10853 = "TALKFONT02/font00/I<502>"
        funcOneMessage(mswk10853)
        mswk10854 = "TALKFONT02/font00/I<503>"
        funcOneMessage(mswk10854)
        mswk10855 = "TALKFONT02/font00/I<504>"
        funcOneMessage(mswk10855)
        funcCloseMessage("talk", "n_leomon", "レオモン")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
