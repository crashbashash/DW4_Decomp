if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("mess", "n_recorder")
        mswk11387 = "TALKFONT01/font00/I<24>"
        funcOneMessage(mswk11387)
        mswk11388 = "TALKFONT01/font00/I<25>"
        funcOneMessage(mswk11388)
        mswk11389 = "TALKFONT01/font00/I<26>"
        funcOneMessage(mswk11389)
        funcCloseMessage("mess", "n_recorder")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
