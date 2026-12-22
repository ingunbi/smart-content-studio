    // All geometry is in centimetres. Shape and colour are deterministic for a
    // particular expedition. Replaying an exposure only needs the shutter time.
    // Build immutable geometry once per forest. Keep the random stream for
    // animated details independent of frame rate and of camera direction.
    int32 LeafSeed10=0, WaterSeed10=0;
    static int Season11(int Seed,bool Warm){
        return Warm?1:(Seed/5)%3;
    }
    static const TCHAR* Weather11(int Seed,bool Warm=false){
        const int Sky11=Season11(Seed,Warm);
        return Sky11==2?TEXT("가랑비"):Sky11==1?TEXT("노을"):TEXT("맑은 아침");
    }
    void ExpeditionForest10(FDesk& D,float T,int Seed10,FVector Eye10,FVector Forward10,bool Fixed)
    {
        using V=FVector;
        using C=FColor;
        const int Sky11=Season11(Seed10,D.LampWarm);
        const bool Late=Sky11==1;
        const bool Rain11=Sky11==2;
        const V Up(0,0,1),East(1,0,0),North(0,1,0);
        const V ViewDir=Forward10.GetSafeNormal();
        const V RightDir=V::CrossProduct(Up,ViewDir).GetSafeNormal();
        const V ViewUp=V::CrossProduct(ViewDir,RightDir);
        // Test a bounding sphere against a wider cone than the widest lens.
        // Camera culling never consumes a value in another object's random stream.
        auto InView=[&](V P,double Radius){
            if(Fixed)return true;
            const V Delta=P-Eye10;
            return V::DotProduct(Delta,ViewDir)+Radius+45.>Delta.Size()*.58;
        };
        auto Dye=[](uint32 K){return C(uint8(K>>16),uint8(K>>8),uint8(K),255);};
        auto Mix=[](C A,C B,double U){
            U=FMath::Clamp(U,0.,1.);
            return C(uint8(A.R+(B.R-A.R)*U),uint8(A.G+(B.G-A.G)*U),uint8(A.B+(B.B-A.B)*U),255);
        };
        auto Hue=[&](uint32 A,uint32 B){
            return Rain11?Mix(Dye(A),Dye(0x477998),.28):Dye(Late?B:A);
        };
        auto Tri=[&](V A,V B,V E,C CA,C CB,C CE){
            const int N=D.Vertices.Num();
            D.Vertices.Append({A,B,E});D.Colors.Append({CA,CB,CE});D.Indices.Append({N,N+1,N+2});
        };
        auto Solid=[&](V A,V B,V E,C K){Tri(A,B,E,K,K,K);};
        auto Quad=[&](V A,V B,V E,V F,C K,C L){
            const int N=D.Vertices.Num();
            D.Vertices.Append({A,B,E,F});D.Colors.Append({K,K,L,L});
            D.Indices.Append({N,N+1,N+2,N,N+2,N+3});
        };
        auto Ring=[](double A){return V(FMath::Cos(A),FMath::Sin(A),0);};
        auto Phase=[](double A){return A-FMath::FloorToDouble(A);};
        FRandomStream Woods(Seed10^0x1dda8);
        auto R=[&](float A,float B){return Woods.FRandRange(A,B);};
        const V SunAxis=Ring(-.59);
        const C Deep=Hue(0x123e43,0x362e4c),Jade=Hue(0x21785d,0x715443);
        const C Grass=Hue(0x81bc3e,0xd2ac43),Lime=Hue(0xc7dd58,0xffcf68);
        const C Gold10=Hue(0xfffaac,0xffce56),Foam=Hue(0xe6fffb,0xffefce);
        const C Pond=Hue(0x159c9d,0x62738c),Shallows=Hue(0x57d7bc,0xf2a46b);
        const C Stone=Hue(0x435466,0x553c51),Quartz=Hue(0xb2c6b7,0xe5a679);
        const C Bark=Hue(0x723d29,0x562636),Ivory=Hue(0xfff5d6,0xffc181);

        // The distant sky and mountains share the map centre. Bake them once.
        const V Valley11(-1290,0,0);
        if(Fixed){
        const int SkyStart11=D.Vertices.Num();
        const C Dawn=Rain11?Dye(0xcad8de):Hue(0xffe7ad,0xff9550);
        const C Blue=Rain11?Dye(0x809eb0):Hue(0x25aee1,0x985ea1);
        const C High=Rain11?Dye(0x385676):Hue(0x245b9f,0x312d69);
        auto Air=[&](double Z){return Z<9700?Mix(Dawn,Blue,(Z-1000)/8700):Mix(Blue,High,(Z-9700)/24000);};
        for(int I=0;I<40;++I){
            V A=Valley11+Ring(I*UE_DOUBLE_PI/20)*26000,B=Valley11+Ring((I+1)*UE_DOUBLE_PI/20)*26000;
            for(int H:{-7000,1000,9700}){
                const int J=H<0?1000:H==1000?9700:34000;
                Quad(A+Up*H,B+Up*H,B+Up*J,A+Up*J,Air(H),Air(J));
            }
            Solid(A+Up*34000,B+Up*34000,Valley11+Up*34000,High);
        }
        const V Across(-SunAxis.Y,SunAxis.X,0);
        const V Solar=Valley11+SunAxis*24400+Up*(Late?6750:10000);
        if(!Rain11){
            const C Glow=Hue(0xffec90,0xffaf51);
            for(int I=0;I<48;++I){
                auto Ray=[&](int J){
                    const V P=Ring(J*UE_DOUBLE_PI/24);
                    return Across*P.X+Up*P.Y;
                };
                const V P=Ray(I),Q=Ray(I+1);
                const V A=Solar+P*960,B=Solar+Q*960;
                const V E=Solar+P*4820,F=Solar+Q*4820;
                Solid(Solar,A,B,Ivory);
                Tri(A,B,E,Glow,Glow,Air(E.Z-Valley11.Z));
                Tri(E,F,B,Air(E.Z-Valley11.Z),Air(F.Z-Valley11.Z),Glow);
                if(I%4==0){
                    const V Tip=Solar+P*4090-SunAxis*8;
                    Tri(A-SunAxis*8,B-SunAxis*8,Tip,Gold10,Gold10,Mix(Glow,Air(Tip.Z-Valley11.Z),.82));
                }
            }
        }
        for(int I=0;I<21;++I){
            const V N=Ring(I*.299+.14),Side(-N.Y,N.X,0);
            const V P=Valley11+N*21200+Up*R(3350,9050);
            const C Base=Rain11?Dye(0x8194a2):Hue(0xa6d8e6,0xe88480),Cap=Rain11?Dye(0xb4c3ca):Hue(0xfffcea,0xffdda7);
            for(int J=-3;J<=3;++J){
                const V M=P+Side*(J*498)-N*(7*J);
                const float H=(4-FMath::Abs(J))*R(121,280);
                if(InView(M,2100))
                    Quad(M-Side*1380,M+Side*1010,M+Side*320+Up*H,M-Side*235+Up*H,Base,Cap);
            }
        }
        for(int I=SkyStart11;I<D.Vertices.Num();++I)D.Vertices[I]=Valley11+(D.Vertices[I]-Valley11)*6.;
        for(int Layer=0;Layer<3;++Layer){
            const double Dist=Layer==0?16300:Layer==1?10800:7660;
            const C Foot=Layer==0?Dawn:Layer==1?Hue(0xb0d6cc,0xffb273):Hue(0x8fc8b9,0xdb8a70);
            const C Crest=Layer==0?Hue(0x658ab0,0x9a6199):Layer==1?Hue(0x498c98,0x83587f):Hue(0x297a76,0x5f4760);
            auto Ridge=[&](int I){
                const double U=I*UE_DOUBLE_PI/42;
                const double H=(.208-.050*Layer)+.047*FMath::Sin(8*U+Layer)+.023*FMath::Cos(13*U);
                return Valley11+Ring(U)*Dist+Up*Dist*(H+R(-.031f,.031f));
            };
            const V First=Ridge(0);
            V P=First;
            for(int I=1;I<=84;++I){
                const V Q=I<84?Ridge(I):First;
                const V M=(P+Q)*.5;
                if(InView(M-Up*(M.Z*.5),3800)){
                    const V A(P.X,P.Y,-300),B(Q.X,Q.Y,-300);
                    Tri(A,B,Q,Foot,Foot,Crest);Tri(P,A,Q,Mix(Crest,Foot,.28),Foot,Crest);
                    if(Layer==0){
                        const V Nudge=-Ring((I-.5)*UE_DOUBLE_PI/42)*10;
                        auto SnowEdge=[&](V Y){
                            Y.Z=FMath::Min(Y.Z,3240.+310.*FMath::Cos((Y.Y+Y.X)*.003));
                            return Y+Nudge;
                        };
                        const C Snow=Hue(0xfffae7,0xffdfa0),Ice=Hue(0xb3d3ea,0xc88397);
                        Quad(SnowEdge(P),SnowEdge(M),M+Nudge,P+Nudge,Ice,Snow);
                        Quad(SnowEdge(M),SnowEdge(Q),Q+Nudge,M+Nudge,Ice,Snow);
                    }
                }
                P=Q;
            }
        }

        }

        // A mottled, level meadow, without raised patches over the walking trail.
        auto Turf=[&](V P){
            const double A=.35*FMath::Sin(.004*P.X+.001*P.Y)+.28*FMath::Sin(.006*P.Y-.002*P.X)
                          +.17*FMath::Cos(.014*P.X+.009*P.Y);
            const double B=FMath::Max(FMath::Abs(P.X+1290.)/4060,FMath::Abs(P.Y)/2520);
            return Mix(Mix(Grass,Lime,A*.49+.17),Jade,FMath::Max(0.,B-.62)*1.12+.13-A*.33);
        };
        constexpr int Cells=24,Cols11=38;
        V Row[Cells+1];C Shades[Cells+1];
        if(Fixed)for(int I=0;I<=Cols11;++I){
            V Prev=V::ZeroVector;C PrevK=Deep;
            for(int J=0;J<=Cells;++J){
                const V P(-5350+8120.*I/Cols11, -2520+5040.*J/Cells,0);
                const C K=Turf(P);
                if(I>0&&J>0&&InView(P-V(111,105,0),175)){
                    Tri(Prev,Row[J-1],P,PrevK,Shades[J-1],K);
                    Tri(Prev,P,Row[J],PrevK,K,Shades[J]);
                }
                if(I>0){Prev=Row[J];PrevK=Shades[J];}
                Row[J]=P;Shades[J]=K;
            }
        }
        // Shared sides form one unbroken bank, even where the four streams meet.
        auto Edge=[&](int Side,double U,double Offset){
            const V N=Side==0?East:Side==1?North:Side==2?-East:-North;
            const V AcrossBank(-N.Y,N.X,0);
            return Valley11+N*((Side%2==0?4060:2520)+Offset)+AcrossBank*(U*((Side%2==0?2520:4060)+Offset));
        };
        auto Bank=[&](int Side,double U,bool Far){
            const V P=Edge(Side,U,0);
            const double Noise=FMath::Sin(P.X*.003+P.Y*.004)+.44*FMath::Cos(P.X*.009-P.Y*.012);
            return Edge(Side,U,Far?1160+130*Noise:96+37*Noise);
        };
        const C Gravel=Hue(0xe0b969,0xff984c),Mist=Hue(0x4a9a82,0x996279);
        if(Fixed)Quad(V(-7400,-6500,-18),V(6500,-6500,-18),V(6500,6500,-18),V(-7400,6500,-18),Pond,Pond);
        if(Fixed)for(int Side=0;Side<4;++Side){
            for(int J=-16;J<16;++J){
                const double U=J/16.,W=(J+1)/16.;
                const V P=Edge(Side,U,0),Q=Edge(Side,W,0);
                const V A=Bank(Side,U,false),B=Bank(Side,W,false);
                const V E=Bank(Side,U,true),F=Bank(Side,W,true);
                const V G=Edge(Side,U,2430),H=Edge(Side,W,2430);
                const V L=Edge(Side,U,4150),M=Edge(Side,W,4150);
                if(InView((P+Q)*.5,350)){
                    Tri(P,A,B,Turf(P),Grass,Grass);Tri(P,B,Q,Turf(P),Grass,Turf(Q));
                    Quad(A,B,B+(B-Q)*.22-Up*24,A+(A-P)*.22-Up*24,Gravel,Stone);
                }
                if(InView((E+F)*.5,2250)){
                    Quad(E-Up*27,F-Up*27,F+Up*26,E+Up*26,Deep,Grass);
                    Quad(E+Up*26,F+Up*26,H+Up*154,G+Up*154,Grass,Jade);
                    Quad(G+Up*154,H+Up*154,M+Up*300,L+Up*300,Jade,Deep);
                    const V Width=(F-E)*.57;
                    for(int J2=0;J2<4;++J2){
                        V Base=G+(H-G)*(J2*.25)+Up*123;
                        const double Height=540+255*FMath::Sin(J2*35.+Side*.7+J)+120*FMath::Sin(Base.X*.004+Base.Y*.006);
                        Tri(Base-Width,Base+Width,Base+Up*Height,Deep,Deep,Mist);
                    }
                }
            }
        }
        // Faceted volumes with a shadow underside, an offset shoulder and a lit crown.
        auto Crown=[&](V P,V Ext,C Base,C Top,bool Simple=false){
            const float Turn=R(0,6);
            const V Apex=P+Ext*V(.17,-.12,1),Bottom=P-Up*Ext.Z;
            V A=P+Ring(Turn)*Ext,B=P+Ring(Turn+.52f)*Ext*.78+Up*Ext.Z*.62;
            if(Simple){
                for(int I=1;I<=5;++I){
                    const V E=P+Ring(Turn+I*2.*UE_DOUBLE_PI/5)*Ext;
                    Solid(Bottom,E,A,Base);
                    Tri(A,E,Apex,Mix(Base,Top,.42),Mix(Base,Top,.28),Top);
                    A=E;
                }
                return;
            }
            for(int I=1;I<=6;++I){
                const double Angle=Turn+I*(UE_DOUBLE_PI/3);
                const V Unit=Ring(Angle),E=P+Unit*Ext,F=P+Ring(Angle+.52)*Ext*.78+Up*Ext.Z*.62;
                const double U=.42+.27*V::DotProduct(Unit,SunAxis);
                Solid(Bottom,E,A,Mix(Base,Top,U*.25));
                Solid(A,E,B,Mix(Base,Top,U*.92));Solid(B,E,F,Mix(Base,Top,U+.10));
                Solid(B,F,Apex,Mix(Base,Top,U+.49));
                A=E;B=F;
            }
        };
        auto Timber=[&](V P,V Q,double W,double H,C Wood,int Sides=6){
            const V Dir=(Q-P).GetSafeNormal();
            const V Axis=V::CrossProduct(Dir,FMath::Abs(Dir.Z)>.9?North:Up).GetSafeNormal();
            const V Other=V::CrossProduct(Dir,Axis);
            V Last=Axis;
            for(int J=1;J<=Sides;++J){
                const V U=Ring(J*2.*UE_DOUBLE_PI/Sides);
                const V N=Axis*U.X+Other*U.Y;
                const double Light=.25+.19*V::DotProduct((N+Last)*.5,SunAxis+Up);
                const C K=Mix(Mix(Deep,Wood,.68),Ivory,Light*.4);
                Quad(P+Last*W,P+N*W,Q+N*H,Q+Last*H,K,Mix(K,Wood,.8));
                Last=N;
            }
        };
        auto Pine=[&](V P,double H,bool Near){
            const V Tip=P+V(R(-38,38),R(-27,27),H*.86);
            const int Tiers=Near?4:3,Sides=Near?7:5;
            const C Shade=Mix(Deep,Jade,R(0,.42f)),Light=Mix(Jade,Lime,R(.15f,.65f));
            Timber(P,Tip,H*.042,H*.008,Bark,5);
            for(int K=0;K<Tiers;++K){
                const double A=R(0,4);
                const V Core=P+(Tip-P)*(.22+K*.72/Tiers);
                const V Peak=Core+Up*H*(.41-.019*K);
                const double Radius=H*(.252-.15*K/Tiers);
                for(int J=0;J<Sides;++J){
                    const V E=Ring(A+2.*J*UE_DOUBLE_PI/Sides),F=Ring(A+2.*(J+1)*UE_DOUBLE_PI/Sides);
                    const V L=Core+E*Radius-Up*((J%2)*H*.029);
                    const V M=Core+F*Radius-Up*((((J+1)%Sides)%2)*H*.029);
                    const C Hue10=Mix(Shade,Light,.24+.1*K+.27*V::DotProduct(E,SunAxis));
                    Tri(L,M,Peak,Mix(Hue10,Deep,.26),Hue10,Mix(Hue10,Light,.36));
                    if(Near)Solid(Core,L,M,Shade);
                }
            }
        };
        // Each side of the valley has its own mix of conifers and autumn foliage.
        for(int Side=0;Side<4;++Side){
            const V N=Side==0?East:Side==1?North:Side==2?-East:-North;
            const V Span(-N.Y,N.X,0);
            if(Fixed)for(int I=0;I<54;++I){
                Woods.Initialize((Seed10^0x33045)+Side*379+I*7919);
                const bool Near=I<24;
                const double U=Near?(I+R(.16f,.84f))/12.-1:(I-24+R(.1f,.9f))/15.-1;
                V P=Bank(Side,U,true)+N*(Near?R(67,216):R(435,1115));
                const double H=R(510,1180)*(Near?1.:1.04);
                if(!InView(P+Up*H*.5,H*.68))continue;
                const bool Screen=Side==0?FMath::Abs(P.Y)<730:(Side==1||Side==3)&&FMath::Abs(P.X-950)<715;
                if(Screen&&Near)continue;
                const double Size=H*(Screen?.55:1.);
                const V ShadeBase=P-N*137-Up*17.58,Width=Span*Size*.21;
                const V End=ShadeBase-N*Size*.66;
                if(Near)Tri(ShadeBase-Width,ShadeBase+Width,End,Deep,Deep,Mix(Pond,Deep,.19));
                if(!Near||R(0,1)<(Side==0?.83:Side==1?.68:Side==2?.36:.48)){
                    Pine(P,Size,Near);
                }else{
                    const bool Birch=R(0,1)>.55;
                    const V Tip=P+V(R(-66,66),R(-77,77),Size*.76);
                    const double W=Size*(Birch?.027:.042);
                    const C Wood=Birch?Ivory:Bark;
                    const bool RedTree=R(0,1)<.42;
                    const C Base=RedTree?Hue(0x8f3720,0x8d2542):Jade;
                    const C Top=RedTree?Hue(0xff8b24,0xff7332):Lime;
                    Timber(P,Tip,W,W*.4,Wood);
                    for(int K:{-1,1}){
                        const V Bough=P+Span*(K*Size*.19)+Up*(Size*R(.54f,.72f));
                        Timber(P+(Tip-P)*.43,Bough,W*.51,W*.13,Wood,4);
                        Crown(Bough,V(.222,.215,.183)*Size,Base,Top);
                    }
                    Crown(Tip,V(.26,.25,.245)*Size,Base,Top);
                    if(Birch)for(int K=1;K<8;++K){
                        const V Mark=P+(Tip-P)*(K*.076)-N*(W*(1-K*.041));
                        Solid(Mark-Span*(W*.75),Mark+Span*(W*.67)+Up*5,Mark+Up*13,Deep);
                    }
                }
            }
            if(Fixed)for(int I=0;I<35;++I){
                Woods.Initialize((Seed10^0xa345)+Side*753+I*5113);
                const double U=(I+R(.04f,.96f))/17.5-1;
                const V P=Bank(Side,U,true);
                if(InView(P,450)){
                    const double W=R(78,212);
                    const bool Simplify=true;
                    if(I%3==2)Crown(P,V(W,W*.81,W*.63),Stone,Quartz,Simplify);
                    else Crown(P+Up*72,V(W*1.3,W,W*.87),Deep,I%4==0?Lime:Grass,Simplify);
                }
                const V B=Bank(Side,U,false);
                if(!InView(B,430))continue;
                // A distant shrub can go out of view while the near bank remains.
                // Its random turn must not change the reeds or stones at our feet.
                Woods.Initialize((Seed10^0x3c197)+Side*753+I*5113);
                const double W=R(30,92);
                if(I%3==1){
                    Crown(B+N*78,V(W,W*.92,W*.8),Stone,Quartz);
                    Crown(B+N*87+Span*(W*.92),V(W*.54,W*.55,W*.47),Stone,Quartz);
                }
                for(int J=0;J<7;++J){
                    const V Root=B+N*55+Span*(J*10-31)-Up*20;
                    const V Tip=Root+Span*((J-3)*10)+Up*R(35,89);
                    Tri(Root-Span*4,Root+Span*4,Tip,Deep,Jade,Lime);
                }
                if(I%3==2){
                    const V Base=B+N*76-Up*18;
                    const V Tip=Base+Up*107;
                    Quad(Base-Span*1.7,Base+Span*1.7,Tip+Span*1.7,Tip-Span*1.7,Jade,Grass);
                    Timber(Tip-Up*21,Tip+Up*7,5,4,Bark,5);
                }
            }
            if(!Fixed)continue;
            Woods.Initialize((Seed10^0x39faa)+Side*421);
            for(int I=0;I<176;++I){
                const V P=Edge(Side,R(-1,1),R(115,1160))-Up*17.17;
                const float Glint=FMath::Sin(I*58.f);
                const V Length=Span*R(16,98)*(1+.32*Glint);
                const V Width=N*R(5,23);
                if(!InView(P,139))continue;
                const C K=Mix(Pond,I%5?Shallows:Foam,.47+.38*Glint);
                Solid(P+Length,P-Length,P+Width,K);
            }
        }
        // Two islands anchor the tree and fire tower without narrowing the meadow.
        auto Island=[&](V P,double W){
            for(int I=0;I<14;++I){
                const V A=Ring(I*UE_DOUBLE_PI/7)*W,B=Ring((I+1)*UE_DOUBLE_PI/7)*W;
                Tri(P+Up*24,P+A,P+B,Lime,Grass,Grass);
                Quad(P+A,P+B,P+B*1.15-Up*24,P+A*1.15-Up*24,Gravel,Stone);
                if(I%2==1)Crown(P+A,V(60,82,47),Stone,Quartz);
            }
        };
        // South. A massive, crooked amber maple, with a low fork, lit leaves and roots.
        const V Maple(950,-2900,0);
        Woods.Initialize(0x14fa1);
        if(InView(Maple+Up*515,940)){

            const C Heart=Hue(0x7e3219,0x91221c),Copper=Hue(0xfe8a12,0xfe5025),Amber=Hue(0xffdf27,0xffad1a);
            if(Fixed){
                Island(Maple,315);
                const V Fork=Maple+V(49,13,264),Knot=Maple+V(-48,-12,479);
                Timber(Maple,Fork,99,80,Bark,9);Timber(Fork-Up*35,Knot,81,57,Bark,8);
                Timber(Knot-Up*28,Maple+V(35,0,842),61,28,Bark,7);
                for(int I=0;I<9;++I){
                    const V A=Ring(I*UE_DOUBLE_PI*2./9);
                    Timber(Maple+Up*119,Maple+A*244+Up*9,52,11,Bark,6);
                    const V Elbow=Fork+A*207+Up*R(70,228);
                    const V Bough=Maple+A*R(286,426)+Up*R(476,688);
                    Timber(Fork,Elbow,44,32,Bark);Timber(Elbow,Bough,32,21,Bark);
                    Crown(Bough,V(211,173,142),Heart,Amber);
                    Crown(Bough+V(R(-67,77),11,92),V(181,211,116),Copper,Gold10);
                    Crown(Bough+A*142-Up*61,V(103,110,86),Heart,Copper);
                    Crown(Maple+A*212+Up*R(31,77),V(94,97,68),Deep,Grass);
                }
                for(int I=0;I<6;++I){
                    const V P=Maple+Ring(I*UE_DOUBLE_PI/3)*189+Up*R(712,807);
                    Crown(P,V(262,236,177),Copper,Amber);
                }
                Crown(Maple+Up*898,V(315,264,163),Copper,Gold10);
                LeafSeed10=Woods.GetCurrentSeed();
            }else{
                Woods.Initialize(LeafSeed10);
                for(int I=0;I<41;++I){
                    const double Age=Phase(T*R(.066f,.145f)+I*.383);
                    const V P=Maple+V(R(-530,530),R(-305,305),631*(1-Age)+14)+Ring(T*1.1+I)*72;
                    const V Leaf=Ring(4*T+I)*R(3,10);
                    Tri(P-Leaf,P+Leaf,P+Up*12,Copper,Amber,Gold10);
                }
            }
        }
        // North. Braced cedar trestle, a switchback stair, wraparound balcony,
        // a glass cabin and a vermilion roof. The mast flies a two-piece pennant.
        const V Tower(950,2900,0);
        Woods.Initialize(0x4b7e1);
        if(InView(Tower+Up*623,795)){
            const C Shingle=Hue(0xda3420,0xef3b23),RoofShade=Hue(0x841c28,0x852234);
            if(Fixed){
                Island(Tower,324);
                const C TimberDark=Hue(0x492e2a,0x392433),Pinewood=Hue(0xd6833e,0xe5712c);
                const C Glass=Hue(0x22708a,0xffac42),WindowLight=Hue(0xacebd9,0xffedaa);
                auto Beam=[&](V A,V B,double W,C K){Timber(Tower+A,Tower+B,W,W,K,4);};
                auto Plinth=[&](V P,double W,double Z,C K){
                    P+=Tower;
                    const V A=P+V(-W,-W,0),B=P+V(W,-W,0),E=P+V(W,W,0),F=P+V(-W,W,0);
                    const V H=Up*Z;
                    Quad(A,B,E,F,TimberDark,TimberDark);
                    Quad(A+H,B+H,E+H,F+H,K,K);
                    Quad(A,B,B+H,A+H,K,K);Quad(E,F,F+H,E+H,K,K);
                    Quad(B,E,E+H,B+H,Bark,K);Quad(F,A,A+H,F+H,Bark,K);
                };
                for(int S:{-1,1})for(int J:{-1,1}){
                    const V Foot(167*S,167*J,0),Top(124*S,124*J,781);
                    Plinth(Foot,32,54,Stone);
                    Beam(Foot,Top,24,Bark);
                }
                for(int Tier=0;Tier<3;++Tier){
                    const double H=48+Tier*237.,W=165-Tier*14;
                    for(int Side=0;Side<4;++Side){
                        const V N=Ring(Side*UE_DOUBLE_PI*.5),U(-N.Y,N.X,0);
                        auto Join=[&](int S,double J){return (N+U*S)*(W-14*J)+Up*(H+J*237);};
                        Beam(Join(-1,0),Join(1,0),17,TimberDark);
                        Beam(Join(-1,0),Join(1,1),12,Pinewood);
                        Beam(Join(1,0),Join(-1,1),12,Bark);
                    }
                    const double Flip=Tier%2?-1.:1.;
                    Beam(V(-117*Flip,0,H),V(117*Flip,0,H+237),24,TimberDark);
                    for(int I=0;I<13;++I){
                        const V StepBase=V((-117+I*18)*Flip,0,H+I*18.23);
                        Beam(StepBase-North*41,StepBase+North*41,9,Pinewood);
                    }
                }
                Plinth(V(0,0,758),233,31,Bark);
                Plinth(V(0,0,789),237,11,Pinewood);
                Plinth(V(0,0,800),147,84,Shingle);
                Plinth(V(0,0,881),153,12,Ivory);
                for(int Side=0;Side<4;++Side){
                    const V N=Ring(Side*UE_DOUBLE_PI*.5),U(-N.Y,N.X,0);
                    auto Along=[&](double X,double Y,double Z){return N*X+U*Y+Up*Z;};
                    for(int I=-3;I<3;++I){
                        const V A=Along(146,49*I,884),B=Along(146,49*(I+1),884);
                        Quad(Tower+A,Tower+B,Tower+B+Up*105,Tower+A+Up*105,Glass,WindowLight);
                        Beam(A,A+Up*112,5,TimberDark);
                    }
                    for(int I=-3;I<3;++I)Beam(Along(220,73*I,796),Along(220,73*I,875),6,Bark);
                    Beam(Along(220,-220,875),Along(220,220,875),8,Ivory);
                    Beam(Along(220,-220,839),Along(220,220,839),6,Pinewood);
                    const V Tip=Tower+Up*1105;
                    const V A=Tower+Along(198,-198,990),B=Tower+Along(198,198,990);
                    Tri(A,B,Tip,Side%2?RoofShade:Shingle,Shingle,Side%2?Shingle:Pinewood);
                    Beam(A-Tower,Tip-Tower,6,RoofShade);
                }
                Plinth(V(0,0,979),198,13,TimberDark);
                Beam(Up*1085,Up*1273,6,Bark);
            }else{
                const V A=Tower+Up*1260,B=A+V(83,-21,10*FMath::Sin(T*4));
                const V E=B+V(97,18*FMath::Sin(T*6),12*FMath::Sin(T*4+1.5));
                Quad(A,B,B-Up*64,A-Up*64,Shingle,Shingle);
                Quad(B,E,E-Up*64,B-Up*64,Ivory,Gold10);
                Solid(E,E-Up*64,E+V(55,-16,-26),Shingle);
            }

            }
        // East. Three curtains of water follow a pair of basalt shelves.
        const V Cascade(3200,0,0);
        Woods.Initialize(0x77ac5);
        if(InView(Cascade+Up*347,1530)){
            const C Andesite=Hue(0x394957,0x4d394e),Basalt=Hue(0x677982,0x8f6572);
            const C Rapids=Hue(0x53dfea,0x8ecbdd),River=Hue(0x137fb5,0x346ca7);
            if(Fixed){
                auto Cliff=[&](V Base,double Radius,double H){
                    const V Tip=Base+Up*H;
                    const double Angle=R(0,5);
                    for(int I=0;I<7;++I){
                        const V A=Ring(Angle+2*I*UE_DOUBLE_PI/7)*Radius;
                        const V B=Ring(Angle+2*(I+1)*UE_DOUBLE_PI/7)*Radius;
                        const V P=Tip+A*.81,Q=Tip+B*.81;
                        const C Facet=Mix(Andesite,Basalt,.53-.35*A.Y/Radius);
                        Quad(Base+A,Base+B,Q,P,Mix(Facet,Deep,.35),Facet);
                        Quad(P,Q,Q+Up*17,P+Up*17,Jade,Grass);
                        Tri(P+Up*17,Q+Up*17,Tip+Up*27,Grass,Grass,Lime);
                        if(I%3==0)Tri(P,Q,P*.59+Q*.41-Up*(H*.18),Facet,Facet,Andesite);
                    }
                };
                for(int I=-5;I<=5;++I){
                    const double H=680+FMath::Abs(I)*36+R(-102,50);
                    const V Base(3780+R(-50,95),I*193,-28);
                    Cliff(Base,245,H);
                    if(FMath::Abs(I)>1)Pine(Base+Up*H,R(274,639),true);
                }
                for(int Sign:{-1,1}){
                    for(int I=0;I<4;++I){
                        const V P=Cascade+V(R(63,271),Sign*(388+I*195),-24);
                        const float H=R(246,653);
                        Cliff(P,R(146,218),H);
                        if(I%2==1)Pine(P+Up*H,R(286,451),true);
                    }
                    for(int I=0;I<7;++I){
                        const V P=Cascade+V(R(-162,123),Sign*(304+I*78),0);
                        const V Rad(R(105,196),R(84,162),R(65,184));
                        Crown(P,Rad,Stone,Quartz);
                        Crown(P+Up*(Rad.Z*.59),Rad*.65,Deep,Grass);
                    }
                }
                Cliff(Cascade+V(504,0,-26),211,640);
                Cliff(Cascade+V(254,0,-26),216,271);
                auto Shelf=[&](V P,double W,double Depth,double H){
                    const V A=P-North*W,B=P+North*W;
                    Quad(A-Up*H,B-Up*H,B,A,Andesite,Basalt);
                    Quad(A,B,B+East*Depth,A+East*Depth,Rapids,River);
                };
                Shelf(V(3510,0,664),192,337,410);
                Shelf(V(3259,0,277),230,289,300);
                WaterSeed10=Woods.GetCurrentSeed();
            }else{
                Woods.Initialize(WaterSeed10);
                auto Curtain=[&](V Lip,double H,double W,double Drift,double Speed){
                    const V Drop=Lip-East*Drift-Up*H;
                    for(int I=0;I<14;++I){
                        const double L=I/7.-1.,U=(I+1)/7.-1.;
                        auto Flow=[&](double Along,double Fall){
                            const double Ripple=5.*FMath::Sin(Along*10.);
                            return Lip+North*(Along*W*(1+Fall*.14))+East*(Ripple-Drift*Fall)-Up*(H*Fall*Fall);
                        };
                        const C Line=Mix(Rapids,Foam,R(.3f,.95f)),Veil=Mix(River,Rapids,R(.34f,.83f));
                        Quad(Flow(L,0),Flow(U,0),Flow(U,.29),Flow(L,.29),Foam,Line);
                        Quad(Flow(L,.29),Flow(U,.29),Flow(U,.77),Flow(L,.77),Line,Veil);
                        Quad(Flow(L,.77),Flow(U,.77),Flow(U,1),Flow(L,1),Veil,Foam);
                        const double F=Phase(T*Speed+I*.291);
                        const V A=Flow((L+U)*.5,F)-East*4;
                        const V B=Flow((L+U)*.5,FMath::Min(F+.20,1.))-East*4;
                        Tri(A-North*4,A+North*4,B,Line,Foam,Foam);
                        if(I%2==0)Crown(Drop+North*(L*W)+Up*21,V(79,69,30+9*FMath::Sin(T*5+I)),Rapids,Foam,true);
                    }
                    for(int I=0;I<28;++I){
                        const double F=Phase(T*R(.88f,1.9f)+I*.73);
                        const V P=Drop+North*R(-1,1)*W-East*(F*R(38,161))+Up*(H*R(.59f,1.13f)*F*(1-F));
                        const double U=R(2,8)*(1-F*.58);
                        Solid(P-RightDir*U,P+RightDir*U,P+Up*(U*2.5),Foam);
                    }
                };
                Curtain(V(3499,0,667),390,181,199,1.02);
                Curtain(V(3238,-72,282),300,145,238,1.41);
                Curtain(V(3255,144,280),298,66,218,1.28);
                for(int K=0;K<4;++K){
                    const double F=Phase(T*.54+K*.25);
                    const V P(3032,0,-16.2);
                    const C Glow=Mix(Foam,Pond,F);
                    for(int J=-9;J<9;++J){
                        const V A=Ring(UE_DOUBLE_PI+J*.162)*V(88+108*F,210+161*F,1);
                        const V B=Ring(UE_DOUBLE_PI+(J+1)*.162)*V(88+108*F,210+161*F,1);
                        Quad(P+A,P+B,P+B*1.056,P+A*1.056,Glow,Glow);
                    }
                }
            }
        }
#include "West.inl"
        // Bake meadow grass into the ground once. Use a thin second layer
        // for the moving tips and flowers, keeping the path and creek clear.
        const int Blades11=Fixed?2950:(D.Eco?424:760);
        Woods.Initialize(Seed10^(Fixed?0x4ac59:0x1901b));
        const C Straw=Hue(0xf4ef79,0xffdf67),Stem=Hue(0x468839,0x8f6f31);
        FRandomStream Flowers(0);
        for(int I=0;I<Blades11;++I){
            const V P(R(-5380,2812),R(-2563,2563),0);
            if(FMath::Abs(P.X+3530)<216)continue;
            if(P.X>920 && P.X<1120 && FMath::Abs(FMath::Abs(P.Y)-1660)<92)continue;
            if(P.X>2090 && P.X<2290 && FMath::Abs(P.Y)<92)continue;
            if(!InView(P+Up*10,60))continue;
            const double Dist=Fixed?0.:(Eye10-P).Size();
            const double Cull=I%2?1520.:2100.;
            if(Dist>Cull)continue;
            Flowers.Initialize((Seed10^0x791c)+I*7919);
            const double Scale=FMath::Clamp((Cull-Dist)/570.,0.,1.);
            const double H=Flowers.FRandRange(7.f,16.f)*Scale;
            const V StemDirection=Ring(Flowers.FRandRange(0.f,6.28f));
            const V Cross(-StemDirection.Y,StemDirection.X,0);
            const V Breeze=Fixed?V::ZeroVector:East*(2.2*FMath::Sin(3.5*T+P.Y*.012+P.X*.018));
            const C Base=Mix(Stem,Jade,Flowers.FRand()),Tip=Mix(Grass,Straw,Flowers.FRand());
            for(int K=-1;K<=1;++K){
                const V B=P+StemDirection*(K*5)-Up*.6;
                const V A=StemDirection*2.9+Cross*(K*2.1);
                const V Peak=B+StemDirection*(K*H*.63)+Up*(H*(K==0?1.09:.83))+Breeze;
                Tri(B-A,B+A,Peak,Base,Base,Tip);
            }
            if(I%(Fixed?9:4)==1){
                const C Petal=P.Y<-760?Gold10:P.X>900?Hue(0xfaf6ff,0xffedbb):
                               P.Y>840?Hue(0xff8068,0xff8751):Hue(0xddd5ff,0xffd9d4);
                for(int J=-1;J<=(Fixed?0:1);++J){
                    const V B=P+Cross*(J*15)+StemDirection*Flowers.FRandRange(-13.f,13.f);
                    const V Top=B+Up*(Flowers.FRandRange(12.f,18.f)*Scale)+Breeze;
                    const V Side11=Fixed?(J?Cross:StemDirection):RightDir;
                    const V PetalX=Side11*(4*Scale);
                    const V PetalY=Fixed?(Up+Cross*.4)*4:ViewUp*(4*Scale);
                    Solid(B-Side11,B+Side11,Top,Stem);
                    Quad(Top-PetalX,Top-PetalY*.25,Top+PetalX,Top+PetalY*.96,Petal,Petal);
                    if(!Fixed)Solid(Top-PetalX*.38,Top+PetalX*.38,Top+PetalY*.5-ViewDir*.35,Gold10);
                }
            }
        }
        if(Fixed)return;
        // Rain repeats across the valley in a world-aligned lattice. Parallax,
        // drop position and angle therefore survive a shutter freeze.
        if(Rain11){
            Woods.Initialize(Seed10^0x15a5);
            auto Wrapped=[](double V11){return V11-3000.*FMath::FloorToDouble((V11+1500.)/3000.);};
            const C Drop11=Dye(0xc2dfed);
            for(int I=0;I<(D.Eco?150:238);++I){
                const double Fall11=Phase(T*.98+I*.639);
                const V P(Eye10.X+Wrapped(R(-1500,1500)-Eye10.X+Fall11*90),
                          Eye10.Y+Wrapped(R(-1500,1500)-Eye10.Y),760.*(1.-Fall11));
                if(!InView(P,25)||FVector::DistSquared(P,Eye10)<250000.)continue;
                if(P.Y<-1470&&P.Y>-2340&&FMath::Abs(P.X+4450)<475)continue;
                Solid(P-RightDir*.74,P+RightDir*.74,P+Up*22-East*2.65,Drop11);
            }
            return;
        }
        // Swirls of sunlit pollen. Keep the close focus area clear.
        Woods.Initialize(Seed10^0x8392);
        for(int I=0;I<(D.Eco?125:218);++I){
            V P(R(-5530,2900),R(-2700,2700),R(24,440));
            P+=Ring(T*.49+I)*96+Up*(19*FMath::Cos(T*.57+I));
            if(!InView(P,10))continue;
            const double Fade=FMath::Clamp(((Eye10-P).Size()-164.)/326.,0.,1.);
            if(Fade<.05)continue;
            const double W=(1.08+.77*FMath::Sin(T*1.76+I))*Fade;
            Solid(P-RightDir*W,P+RightDir*W,P+ViewUp*(W*1.77),Gold10);
        }
    }
