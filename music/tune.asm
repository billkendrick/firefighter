; Cut and paste the data from the line '; --------BEGIN--------'  to the line '; --------END--------'
; into rmt_feat.s
; --------BEGIN--------
; 
FEAT_SFX		= 0
FEAT_GLOBALVOLUMEFADE	= 0		;RMTGLOBALVOLUMEFADE variable
FEAT_NOSTARTINGSONGLINE	= 0
FEAT_INSTRSPEED		= 1
FEAT_CONSTANTSPEED		= 6		;(0 times)
FEAT_COMMAND1		= 1		;(41 times)
FEAT_COMMAND2		= 0		;(0 times)
FEAT_COMMAND3		= 0		;(0 times)
FEAT_COMMAND4		= 0		;(0 times)
FEAT_COMMAND5		= 0		;(0 times)
FEAT_COMMAND6		= 0		;(0 times)
FEAT_COMMAND7SETNOTE		= 0		;(0 times)
FEAT_COMMAND7VOLUMEONLY		= 0		;(0 times)
FEAT_PORTAMENTO		= 0		;(0 times)
FEAT_FILTER		= 0		;(0 times)
FEAT_FILTERG0L		= 0		;(0 times)
FEAT_FILTERG1L		= 0		;(0 times)
FEAT_FILTERG0R		= 0		;(0 times)
FEAT_FILTERG1R		= 0		;(0 times)
FEAT_BASS16		= 0		;(0 times)
FEAT_BASS16G1L		= 0		;(0 times)
FEAT_BASS16G3L		= 0		;(0 times)
FEAT_BASS16G1R		= 0		;(0 times)
FEAT_BASS16G3R		= 0		;(0 times)
FEAT_VOLUMEONLYG0L		= 0		;(0 times)
FEAT_VOLUMEONLYG2L		= 0		;(0 times)
FEAT_VOLUMEONLYG3L		= 0		;(0 times)
FEAT_VOLUMEONLYG0R		= 0		;(0 times)
FEAT_VOLUMEONLYG2R		= 0		;(0 times)
FEAT_VOLUMEONLYG3R		= 0		;(0 times)
FEAT_TABLETYPE		= 0		;(0 times)
FEAT_TABLEMODE		= 0		;(0 times)
FEAT_TABLEGO		= 0		;(0 times)
FEAT_AUDCTLMANUALSET		= 0		;(0 times)
FEAT_VOLUMEMIN		= 0		;(0 times)
FEAT_EFFECTVIBRATO		= 0		;(0 times)
FEAT_EFFECTFSHIFT		= 0		;(0 times)
; --------END--------
; RMT4 file exported as relocatable source code
; Original size: $062c bytes @ $4000

.export RMT_SONG_DATA
.proc RMT_SONG_DATA
__start:
    .byte "RMT4"
__song_info:
    .byte $10            ; Track length = 16
    .byte $06            ; Song speed
    .byte $01            ; Player Frequency
    .byte $01            ; Format version
; ptrs to tables
__ptrInstrumentTbl:
    .word __InstrumentsTable       ; start + $0010
__ptrTracksTblLo:
    .word __TracksTblLo            ; start + $001c
__ptrTracksTblHi:
    .word __TracksTblHi            ; start + $0055
__ptrSong:
    .word __SongData               ; start + $05a8

; List of ptrs to instruments
__InstrumentsTable:
    .word __Instrument_0		; Hi-Hat closed                   
    .word __Instrument_1		; Organ                           
    .word __Instrument_2		; Hi-Hat open                     
    .word __Instrument_3		; Bass drum                       
    .word __Instrument_4		; Snare drum                      
    .word __Instrument_5		; That Sounds Fine                

__TracksTblLo:
    .byte <__Track_00,<__Track_01,<__Track_02,<__Track_03,<__Track_04,<__Track_05,<__Track_06,<__Track_07
    .byte <__Track_08,<__Track_09,<__Track_0a,<__Track_0b,<__Track_0c,<__Track_0d,<__Track_0e,<__Track_0f
    .byte <__Track_10,<__Track_11,<__Track_12,<__Track_13,<__Track_14,<__Track_15,<__Track_16,<__Track_17
    .byte <__Track_18,<__Track_19,$00,$00,$00,$00,$00,$00
    .byte <__Track_20,<__Track_21,<__Track_22,<__Track_23,<__Track_24,<__Track_25,<__Track_26,<__Track_27
    .byte <__Track_28,<__Track_29,$00,$00,$00,$00,$00,$00
    .byte <__Track_30,<__Track_31,<__Track_32,<__Track_33,<__Track_34,<__Track_35,<__Track_36,<__Track_37
    .byte <__Track_38
__TracksTblHi:
    .byte >__Track_00,>__Track_01,>__Track_02,>__Track_03,>__Track_04,>__Track_05,>__Track_06,>__Track_07
    .byte >__Track_08,>__Track_09,>__Track_0a,>__Track_0b,>__Track_0c,>__Track_0d,>__Track_0e,>__Track_0f
    .byte >__Track_10,>__Track_11,>__Track_12,>__Track_13,>__Track_14,>__Track_15,>__Track_16,>__Track_17
    .byte >__Track_18,>__Track_19,$00,$00,$00,$00,$00,$00
    .byte >__Track_20,>__Track_21,>__Track_22,>__Track_23,>__Track_24,>__Track_25,>__Track_26,>__Track_27
    .byte >__Track_28,>__Track_29,$00,$00,$00,$00,$00,$00
    .byte >__Track_30,>__Track_31,>__Track_32,>__Track_33,>__Track_34,>__Track_35,>__Track_36,>__Track_37
    .byte >__Track_38


; Instrument data

__Instrument_0:
    .byte $0c,$0c,$16,$16,$00,$00,$00,$00,$00,$00,$00,$00,$00,$ff,$18,$00
    .byte $88,$18,$01,$22,$1a,$02,$00,$10,$00
__Instrument_1:
    .byte $0c,$0c,$2b,$2b,$00,$00,$ff,$00,$00,$00,$00,$00,$00,$bb,$0a,$00
    .byte $dd,$0a,$00,$ee,$0a,$00,$ee,$0a,$00,$dd,$0a,$00,$dd,$0a,$00,$dd
    .byte $0a,$00,$cc,$0a,$00,$aa,$0a,$00,$99,$0a,$00,$77,$0a,$00
__Instrument_2:
    .byte $0c,$0c,$2e,$2e,$00,$00,$00,$00,$00,$00,$00,$00,$00,$ff,$18,$02
    .byte $bb,$18,$00,$88,$18,$01,$66,$10,$00,$55,$10,$00,$44,$10,$00,$33
    .byte $10,$00,$22,$10,$00,$22,$10,$00,$11,$10,$00,$11,$10,$00,$00,$10
    .byte $00
__Instrument_3:
    .byte $0c,$0c,$25,$25,$00,$00,$00,$00,$00,$00,$00,$00,$00,$ff,$10,$03
    .byte $ff,$1a,$d0,$ff,$1a,$e0,$bb,$1a,$f0,$77,$1a,$f8,$44,$10,$04,$33
    .byte $10,$04,$33,$10,$04,$00,$10,$00
__Instrument_4:
    .byte $0c,$0c,$3a,$3a,$00,$00,$00,$00,$00,$00,$00,$00,$00,$ff,$10,$07
    .byte $dd,$1a,$98,$cc,$1a,$a8,$bb,$1a,$b8,$22,$1a,$cf,$99,$18,$08,$88
    .byte $18,$08,$77,$18,$08,$66,$18,$08,$55,$18,$08,$44,$18,$08,$33,$18
    .byte $08,$22,$18,$08,$22,$18,$08,$11,$18,$08,$00,$10,$00
__Instrument_5:
    .byte $0c,$0c,$1f,$1f,$00,$00,$40,$00,$00,$00,$00,$00,$00,$44,$0a,$00
    .byte $77,$0a,$00,$aa,$0a,$00,$cc,$0a,$00,$ff,$0a,$00,$66,$0a,$00,$55
    .byte $0a,$00

; Track data
__Track_00:
    .byte $04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04
    .byte $01,$7e,$04,$01,$7e,$04,$01,$7e
__Track_01:
    .byte $87,$05,$89,$05,$8c,$05,$90,$05,$87,$05,$89,$05,$8c,$05,$90,$05
    .byte $87,$05,$89,$05,$8c,$05,$90,$05,$87,$05,$89,$05,$8c,$05,$90,$05
__Track_02:
    .byte $87,$05,$88,$05,$8c,$05,$8f,$05,$87,$05,$88,$05,$8c,$05,$8f,$05
    .byte $87,$05,$88,$05,$8c,$05,$8f,$05,$87,$05,$88,$05,$8c,$05,$8f,$05
__Track_03:
    .byte $c7,$07,$89,$05,$8c,$05,$d0,$07,$87,$05,$89,$05,$cc,$07,$90,$05
    .byte $87,$05,$c9,$07,$8c,$05,$90,$05,$c7,$07,$89,$05,$8c,$05,$90,$05
__Track_04:
    .byte $c7,$07,$88,$05,$8c,$05,$cf,$07,$87,$05,$88,$05,$cc,$07,$8f,$05
    .byte $87,$05,$c8,$07,$8c,$05,$8f,$05,$c7,$07,$88,$05,$8c,$05,$8f,$05
__Track_05:
    .byte $04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04,$01,$7e,$04
    .byte $01,$7e,$04,$01,$7e,$c4,$0b,$7e
__Track_06:
    .byte $3e,$0c,$80,$0e,$7e,$80,$0e,$7e
__Track_07:
    .byte $80,$0e,$fe,$80,$12,$fe,$80,$0e,$7e,$80,$0e,$7e,$80,$12,$fe
__Track_08:
    .byte $3e,$0c,$87,$16,$7e,$87,$16,$7e
__Track_09:
    .byte $8c,$16,$be,$98,$16,$be,$90,$16,$be,$93,$16,$be,$98,$16,$7e,$8c
    .byte $16,$7e
__Track_0a:
    .byte $88,$16,$be,$94,$16,$be,$8c,$16,$be,$8f,$16,$be,$94,$16,$7e,$88
    .byte $16,$7e
__Track_0b:
    .byte $88,$16,$be,$94,$16,$be,$8c,$16,$be,$8f,$16,$be,$94,$16,$7e,$96
    .byte $16,$7e
__Track_0c:
    .byte $98,$16,$be,$8c,$16,$be,$8c,$16,$be,$8c,$16,$be,$8c,$16,$7e,$8c
    .byte $16,$7e
__Track_0d:
    .byte $8c,$16,$be,$88,$16,$be,$88,$16,$be,$88,$16,$be,$88,$16,$7e,$8a
    .byte $16,$7e
__Track_0e:
    .byte $c7,$07,$c9,$07,$cc,$07,$90,$05,$87,$05,$89,$05,$8c,$05,$90,$05
    .byte $87,$05,$89,$05,$8c,$05,$90,$05,$87,$05,$89,$05,$8c,$05,$90,$05
__Track_0f:
    .byte $8c,$16,$be,$8c,$16,$be,$8c,$16,$be,$8c,$16,$be,$8c,$16,$7e,$8c
    .byte $16,$7e
__Track_10:
    .byte $8c,$16,$be,$8c,$16,$be,$8c,$16,$be,$8c,$16,$be,$cc,$15,$7e,$cc
    .byte $15,$7e
__Track_11:
    .byte $cc,$15,$be,$cc,$15,$be,$cc,$15,$be,$cc,$15,$be,$cc,$15,$7e,$87
    .byte $16,$7e
__Track_12:
    .byte $85,$05,$88,$05,$8c,$05,$91,$05,$85,$05,$88,$05,$8c,$05,$91,$05
    .byte $85,$05,$88,$05,$8c,$05,$91,$05,$85,$05,$88,$05,$8c,$05,$91,$05
__Track_13:
    .byte $87,$05,$8a,$05,$8c,$05,$8f,$05,$87,$05,$8a,$05,$8c,$05,$8f,$05
    .byte $87,$05,$8a,$05,$8c,$05,$8f,$05,$87,$05,$8a,$05,$8c,$05,$8f,$05
__Track_14:
    .byte $85,$16,$be,$91,$16,$be,$88,$16,$be,$94,$16,$be,$91,$16,$7e,$8c
    .byte $16,$7e
__Track_15:
    .byte $8f,$16,$be,$93,$16,$be,$8c,$16,$be,$8f,$16,$be,$87,$16,$7e,$8c
    .byte $16,$7e
__Track_16:
    .byte $85,$16,$be,$91,$16,$be,$88,$16,$be,$94,$16,$be,$96,$16,$7e,$94
    .byte $16,$7e
__Track_17:
    .byte $98,$16,$be,$93,$16,$be,$8f,$16,$be,$93,$16,$be,$8c,$16,$7e,$8f
    .byte $16,$7e
__Track_18:
    .byte $c5,$07,$88,$05,$8c,$05,$d1,$07,$85,$05,$88,$05,$cc,$07,$91,$05
    .byte $88,$05,$cc,$07,$91,$05,$d4,$07,$88,$05,$8c,$05,$d1,$07,$94,$05
__Track_19:
    .byte $87,$05,$ca,$07,$8c,$05,$cf,$07,$87,$05,$8a,$05,$cc,$07,$8f,$05
    .byte $8a,$05,$8c,$05,$8f,$05,$d3,$07,$8a,$05,$8c,$05,$cf,$07,$93,$05
__Track_20:
    .byte $cc,$07,$8f,$05,$93,$05,$d8,$07,$8c,$05,$8f,$05,$d3,$07,$98,$05
    .byte $8c,$05,$cf,$07,$93,$05,$98,$05,$cc,$07,$8f,$05,$93,$05,$d8,$07
__Track_21:
    .byte $ca,$07,$8e,$05,$d4,$07,$d6,$07,$8a,$05,$8e,$05,$94,$05,$96,$05
    .byte $8a,$05,$8e,$05,$94,$05,$96,$05,$8a,$05,$8e,$05,$94,$05,$96,$05
__Track_22:
    .byte $8a,$05,$8e,$05,$94,$05,$96,$05,$8a,$05,$8e,$05,$94,$05,$96,$05
    .byte $8a,$05,$8e,$05,$94,$05,$96,$05,$8a,$05,$8e,$05,$94,$05,$96,$05
__Track_23:
    .byte $8a,$16,$be,$8a,$16,$be,$8a,$16,$be,$8a,$16,$be,$ca,$15,$7e,$ca
    .byte $15,$7e
__Track_24:
    .byte $ca,$15,$be,$ca,$15,$be,$ca,$15,$be,$ca,$15,$be,$8f,$16,$7e,$93
    .byte $16,$7e
__Track_25:
    .byte $94,$16,$be,$94,$16,$be,$93,$16,$be,$93,$16,$be,$91,$16,$7e,$91
    .byte $16,$7e
__Track_26:
    .byte $8f,$16,$be,$8f,$16,$be,$8e,$16,$be,$8e,$16,$be,$8c,$16,$7e,$8c
    .byte $16,$7e
__Track_27:
    .byte $88,$16,$be,$88,$16,$be,$8a,$16,$be,$8a,$16,$be,$8c,$16,$7e,$88
    .byte $16,$7e
__Track_28:
    .byte $8a,$16,$be,$8a,$16,$be,$8c,$16,$be,$8c,$16,$be,$8e,$16,$7e,$8a
    .byte $16,$7e
__Track_29:
    .byte $88,$16,$be,$88,$16,$be,$8a,$16,$be,$8a,$16,$be,$8c,$16,$7e,$8e
    .byte $16,$7e
__Track_30:
    .byte $8f,$16,$be,$8f,$16,$be,$93,$16,$be,$8f,$16,$be,$91,$16,$7e,$93
    .byte $16,$7e
__Track_31:
    .byte $96,$16,$be,$96,$16,$be,$96,$16,$be,$96,$16,$be,$d6,$15,$7e,$d6
    .byte $15,$7e
__Track_32:
    .byte $d6,$15,$be,$d6,$15,$be,$d6,$15,$be,$d6,$15,$be,$94,$16,$7e,$96
    .byte $16,$7e
__Track_33:
    .byte $c8,$07,$8c,$05,$8f,$05,$d3,$07,$88,$05,$8c,$05,$cf,$07,$93,$05
    .byte $88,$05,$cc,$07,$8f,$05,$93,$05,$c8,$07,$8c,$05,$8f,$05,$93,$05
__Track_34:
    .byte $c7,$07,$8a,$05,$8c,$05,$cf,$07,$87,$05,$8a,$05,$cc,$07,$8f,$05
    .byte $87,$05,$ca,$07,$8c,$05,$8f,$05,$c7,$07,$8a,$05,$8c,$05,$8f,$05
__Track_35:
    .byte $c5,$07,$88,$05,$8c,$05,$cf,$07,$85,$05,$88,$05,$cc,$07,$8f,$05
    .byte $85,$05,$c8,$07,$8c,$05,$8f,$05,$c5,$07,$88,$05,$8c,$05,$8f,$05
__Track_36:
    .byte $c3,$07,$87,$05,$8a,$05,$cc,$07,$83,$05,$87,$05,$ca,$07,$8c,$05
    .byte $83,$05,$c7,$07,$8a,$05,$8c,$05,$c3,$07,$87,$05,$8a,$05,$8c,$05
__Track_37:
    .byte $c8,$07,$8a,$05,$ce,$07,$d1,$07,$88,$05,$8a,$05,$8e,$05,$91,$05
    .byte $88,$05,$8a,$05,$8e,$05,$91,$05,$88,$05,$8a,$05,$8e,$05,$91,$05
__Track_38:
    .byte $88,$05,$8a,$05,$8e,$05,$91,$05,$88,$05,$8a,$05,$8e,$05,$91,$05
    .byte $88,$05,$8a,$05,$8e,$05,$91,$05,$88,$05,$8a,$05,$8e,$05,$91,$05

; Song data
__SongData:
__Line_00:  .byte $00,$01,$ff,$ff
__Line_01:  .byte $00,$02,$ff,$ff
__Line_02:  .byte $00,$01,$ff,$ff
__Line_03:  .byte $00,$02,$ff,$08
__Line_04:  .byte $00,$03,$ff,$09
__Line_05:  .byte $00,$04,$ff,$0a
__Line_06:  .byte $00,$03,$ff,$09
__Line_07:  .byte $05,$04,$06,$0b
__Line_08:  .byte $05,$03,$07,$0c
__Line_09:  .byte $05,$04,$07,$0d
__Line_0a:  .byte $05,$03,$07,$0f
__Line_0b:  .byte $05,$04,$07,$0d
__Line_0c:  .byte $05,$0e,$07,$10
__Line_0d:  .byte $05,$01,$07,$11
__Line_0e:  .byte $05,$12,$07,$14
__Line_0f:  .byte $05,$13,$07,$15
__Line_10:  .byte $05,$12,$07,$16
__Line_11:  .byte $05,$13,$07,$17
__Line_12:  .byte $05,$18,$07,$14
__Line_13:  .byte $05,$19,$07,$15
__Line_14:  .byte $05,$18,$07,$16
__Line_15:  .byte $05,$20,$07,$17
__Line_16:  .byte $05,$21,$07,$23
__Line_17:  .byte $05,$22,$07,$24
__Line_18:  .byte $05,$33,$07,$25
__Line_19:  .byte $05,$34,$07,$26
__Line_1a:  .byte $05,$35,$07,$27
__Line_1b:  .byte $05,$36,$07,$28
__Line_1c:  .byte $05,$33,$07,$29
__Line_1d:  .byte $05,$34,$07,$30
__Line_1e:  .byte $05,$37,$07,$31
__Line_1f:  .byte $05,$38,$07,$32
__Line_20:  .byte $fe,$08,<__Line_08,>__Line_08

.endproc

