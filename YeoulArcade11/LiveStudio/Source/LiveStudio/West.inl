        // The western extension is a shallow ford. Paths are projected at
        // z=1.65 cm, so water, deck and glade pool stay below 1.3 cm.
        const C Brook11=Hue(0x158ea9,0x476e93), Surf11=Hue(0x68e3d8,0xffc08d);
        auto Bridge11=[](double Y){return FMath::Abs(Y)<157. || FMath::Abs(FMath::Abs(Y)-1490.)<157.;};
        if(Fixed){
            Woods.Initialize(Seed10^0x38a7);
            auto Side11=[](double Y,int K){
                const double Ripple11=25.*FMath::Sin(Y*.0067)+11.*FMath::Sin(Y*.025);
                return V(-3530.+Ripple11+K*(168.+16.*FMath::Cos(Y*.009)),Y,.48);
            };
            for(int I=-33;I<33;++I){
                const V P=Side11(80.*I,-1),Q=Side11(80.*(I+1),-1);
                const V A=Side11(80.*I,1),B=Side11(80.*(I+1),1);
                const V E=(P+A)*.5,F=(Q+B)*.5;
                Quad(P,Q,F,E,Surf11,Brook11);Quad(E,F,B,A,Brook11,Shallows);
                for(int K:{-1,1}){
                    const V L=K<0?P:A,M=K<0?Q:B;
                    Quad(L,M,M+East*(K*28.),L+East*(K*28.),Gravel,Grass);
                    if(Bridge11(L.Y)||Bridge11(M.Y))continue;
                    if(I%3==0){
                        const V Pebble=L+East*K*13;
                        Crown(Pebble,V(27,28,18),Stone,Quartz,true);
                        Crown(Pebble+North*29,V(14,14,12),Stone,Quartz,true);
                    } else {
                        const V Root=L+East*(K*21.);
                        for(int J=-2;J<=2;++J){
                            const V B0=Root+North*(J*6);
                            const V Tip=B0+North*(J*8)+Up*R(17,40);
                            Tri(B0-East*4,B0+East*4,Tip,Jade,Grass,Lime);
                        }
                    }
                }
            }
            const C Oak11=Hue(0xc17a43,0xe3834d), Cedar11=Hue(0xffb657,0xff964d);
            for(int StreamLane11:{-1490,0,1490}){
                const V Deck(-3530,StreamLane11,0);
                // Cut logs with a dark gap and chamfered, sunlit ends.
                for(int I=-8;I<=8;++I){
                    const V A=Deck+V(29.*I,-R(151,163),1.02);
                    const V B=Deck+V(29.*I,R(151,163),1.02);
                    const C Face11=Mix(Oak11,Cedar11,R(.15f,.87f));
                    Quad(A-East*14.5,B-East*14.5,B-East*9,A-East*9,Bark,Face11);
                    Quad(A-East*9,B-East*9,B+East*11,A+East*11,Face11,Mix(Face11,Ivory,.24));
                    Quad(A+East*11,B+East*11,B+East*14.5,A+East*14.5,Oak11,Bark);
                    for(int K:{-1,1}){
                        const V Pin=Deck+V(I*29.,K*123.,1.19);
                        Solid(Pin-East*3,Pin+East*3,Pin+North*4,Bark);
                    }
                }
                for(int K:{-1,1}){
                    V Rail=Deck+North*(K*144.);
                    for(int X:{-230,0,230}){
                        V P=Rail+East*X;
                        const double H=X?76.:59.;
                        Timber(P,P+Up*H,12,10,Bark);
                        Timber(P+Up*46,P+Up*54,12,12,Ivory);
                        for(int J=0;J<6;++J)Solid(P+Up*H,P+Up*H+Ring(J*UE_DOUBLE_PI/3)*10,
                                                  P+Up*H+Ring((J+1)*UE_DOUBLE_PI/3)*10,Cedar11);
                        if(X){
                            const V Lamp11=P+Up*(H+1);
                            Timber(Lamp11,Lamp11+Up*23,8,8,Gold10);
                            Crown(Lamp11+Up*25,V(17,17,7),Bark,Oak11,true);
                        }
                    }
                    for(int X:{-1,1}){
                        const V M=Rail+V(109*X,0,43);
                        Timber(Rail+Up*51,M,5,5,Cedar11);
                        Timber(M,Rail+V(230*X,0,54),5,5,Cedar11);
                    }
                }
            }
            // The interior is navigable up to the rear wall. Use a complete,
            // faceted stone vault with a dark intrados above the clear trail.
            const V Cave11(-4450,-1700,0);
            const C Dark11=Dye(0x152439),Rock11=Hue(0x374356,0x3c304e),Moss11=Hue(0x95be65,0xed9c54);
            for(int K:{-1,1}){
                const V P=Cave11+East*(290*K);
                Crown(P+Up*103,V(157,154,256),Dark11,Stone);
                Crown(P+Up*286,V(144,136,132),Stone,Quartz);
                Crown(P+Up*370,V(134,116,55),Deep,Moss11);
                Crown(P+V(K*65,91,19),V(89,74,81),Rock11,Quartz);
                Crown(P+V(-K*43,109,5),V(66,49,39),Rock11,Stone);
                Crown(P+V(0,-194,139),V(132,163,250),Dark11,Stone);
                Pine(P+Up*383,K<0?435:334,false);
            }
            Crown(Cave11+V(0,-440,23),V(314,312,465),Dark11,Stone);
            Crown(Cave11+V(0,-354,378),V(307,222,152),Stone,Moss11);
            const V Rim11[]={V(-275,0,50),V(-171,0,187),V(-95,0,256),V(47,0,281),V(149,0,234),V(227,0,80)};
            for(int J=0;J<5;++J){
                const V P=Cave11+Rim11[J],Q=Cave11+Rim11[J+1];
                const V Cap11=Up*158,Front11=North*138,Back11=-North*370;
                Quad(P+Front11,Q+Front11,Q+Back11,P+Back11,Rock11,Dark11);
                Quad(P+Front11,Q+Front11,Q+Front11+Cap11,P+Front11+Cap11,J%2?Rock11:Stone,Quartz);
                Quad(P+Front11+Cap11,Q+Front11+Cap11,Q+Back11+Cap11,P+Back11+Cap11,Moss11,Deep);
                Crown((P+Q)*.5+Up*160+North*74,V(92,93,62),Deep,Moss11);
                for(int K=0;K<3;++K){
                    const V Root=FMath::Lerp(P,Q,K/3.)+Front11+North*8+Up*162;
                    const V Tip=Root-Up*R(39,177);
                    Tri(Root-East*17,Root+East*17,Tip,Moss11,Grass,Jade);
                }
            }
            Quad(Cave11+V(-265,164,.49),Cave11+V(265,164,.49),Cave11+V(251,-351,.49),Cave11+V(-251,-351,.49),Jade,Dark11);
            for(int K:{-1,1})for(int J=0;J<8;++J){
                const V P=Cave11+V(K*R(105,146),R(-109,120),0);
                const V Tip=P+Up*R(9,27);
                Timber(P,Tip,3,2,Ivory,4);
                Crown(Tip,V(10,10,5),Brook11,Surf11,true);
            }
            // Slabs form a moss-covered ridge. A single cairn breaks the skyline.
            const V Ridge11(-4400,2060,0);
            Crown(Ridge11+Up*80,V(321,289,281),Rock11,Quartz);
            Crown(Ridge11+Up*252,V(243,232,111),Deep,Moss11);
            for(int J=0;J<9;++J){
                const V P=Ridge11+Ring(2.*UE_DOUBLE_PI*J/9.)*219;
                double H=R(62,196);
                Crown(P+Up*(H*.35),V(112,105,H),Rock11,Quartz);
                Crown(P+Up*(H*1.08),V(88,84,H*.27),Deep,Moss11,true);
            }
            Pine(Ridge11+V(-96,64,281),565,true);
            for(int J=0;J<4;++J)Crown(Ridge11+V(88,-28,343+J*31),V(78-14*J,62-12*J,24),Stone,Quartz);
        }
        // All three pools are centred on the actual drinking spots.
        for(int I=0;I<3;++I){
            const V P=Glade10(I)+V(110,0,.62);
            if(!InView(P,116))continue;
            if(Fixed){
                for(int J=0;J<16;++J){
                    const V A=Ring(J*UE_DOUBLE_PI/8.)*(63.+5.*FMath::Sin(J*2.));
                    const V B=Ring((J+1)*UE_DOUBLE_PI/8.)*(63.+5.*FMath::Sin(((J+1)%16)*2.));
                    Tri(P,P+A,P+B,Brook11,Surf11,Shallows);
                    Quad(P+A,P+B,P+B*1.20,P+A*1.20,Gravel,Grass);
                    if(J<4||J>12)Crown(P+A*1.1,V(11,12,7),Stone,Quartz,true);
                }
            }else{
                const double U=Phase(T*.65+I*.31);
                const V Mid=P+V(-33,0,.54);
                const C Tint11=Mix(Foam,Brook11,U);
                for(int J=0;J<9;++J){
                    const V A=Ring(J*2*UE_DOUBLE_PI/9.),B=Ring((J+1)*2*UE_DOUBLE_PI/9.);
                    Quad(Mid+A*(U*26),Mid+B*(U*26),Mid+B*(3+U*26),Mid+A*(3+U*26),Tint11,Tint11);
                }
            }
        }
        if(!Fixed && FMath::Abs(Eye10.X+3530)<3170){
            for(int J=0;J<87;++J){
                const V P(-3530.+114.*FMath::Sin(J*3.38),5240.*(Phase(T*.021+J*.633)-.5),.84);
                if(!InView(P,65)||Bridge11(P.Y))continue;
                const double W=6.+12.*Phase(J*.334);
                Tri(P-East*W,P+East*W,P+North*(13+W),Surf11,Foam,Brook11);
            }
        }
