    // All navigation and visibility tests share these world-space positions in cm.
    struct FGrove10{float X,Y,R;FVector Root()const{return {X,Y,0};}};
    static const TArray<FGrove10>& Woods10(){
        static const TArray<FGrove10> Layout={
            {-480,0,345},{-1270,-897,283},{-1270,897,283},{760,-824,275},{760,824,275},
            {-2010,-1204,190},{-1860,1532,219},{-225,-2022,190},{-90,1980,225},
            {1740,-1755,222},{1740,1755,220},{2370,-963,171},{2370,963,171},
            {-2015,591,107},{-1870,-605,110},{-1100,-2130,117},{-965,2122,137},
            {1720,-2324,117},{1980,2320,107},{2670,400,93},{2620,-460,100},
            {-1360,455,164},{-1360,-455,164},{-634,855,236},{-634,-855,236},
            {-5055,-1010,177},{-4100,-585,170},{-4053,688,193},{-5090,1155,215},
            {-2860,-873,249},{-2850,958,258},{-2760,2110,201},{-2740,-2065,229},
            {-2975,351,136},{-2193,-1774,124},{-4700,2350,74},
            {-4740,-1700,148},{-4160,-1700,148},{-4450,-2140,275},{-4400,2060,300}};
        return Layout;
    }
    static FVector Unit10(float Angle){
        return FRotator(0,Angle,0).Vector();
    }
    static FVector Glade10(int I){
        return I==1?FVector(2080,0,0):FVector(908,(I-1)*1660,0);
    }
    static const TCHAR* Area10(int I){
        return I==0?TEXT("황금나무 숲"):I==1?TEXT("폭포 앞 초원"):TEXT("전망대 언덕");
    }
    static bool Block10(FVector A,FVector B){
        A.Z=B.Z=0;const FVector AB=B-A;
        for(const auto& G:Woods10()){
            const float U=FMath::Clamp(float(((G.Root()-A)|AB)/FMath::Max(1.,AB.SizeSquared())),0.f,1.f);
            if(FVector::DistSquared2D(G.Root(),A+AB*U)<G.R*G.R*.85f)return true;
        }
        return false;
    }
    static FVector Clamp10(FVector P,float Gap){
        P.X=FMath::Clamp(P.X,-5350.,2770.);P.Y=FMath::Clamp(P.Y,-2520.,2520.);
        for(const auto& G:Woods10()){
            const auto Rel=P-G.Root();
            if(Rel.SizeSquared2D()<FMath::Square(G.R+Gap))
                P=G.Root()+Rel.GetSafeNormal2D()*(G.R+Gap);
        }
        return P;
    }
    // A clump is a single sight-blocker: rock at its heart, moss at its feet,
    // a shaded crown and small broken twig silhouettes at eye level.
    static void DrawThickets10(FDesk& D,float Now,FVector Eye,FVector Gaze,int Seed,bool Fixed){
        FRandomStream Flora(Seed*817+7471);
        auto Raw=[&](FVector A,FVector B,FVector E,uint32 Hex){
            int N=D.Vertices.Num();
            D.Vertices.Append({A,B,E});D.Indices.Append({N,N+1,N+2});
            FColor C(Hex>>16,(Hex>>8)&255,Hex&255,255);
            D.Colors.Append({C,C,C});
        };
        auto Crown=[&](FVector P,FVector S,uint32 A,uint32 B,uint32 Top,float Twist){
            const FVector High=P+FVector(0,0,S.Z),Low=P-FVector(0,0,S.Z);
            FVector Prev{},Prior{};
            for(int J=0;J<=7;++J){
                const FVector Dir=Unit10(Twist+(J%7)*(360.f/7));
                const FVector E=P+S*(Dir*(J%7%2?.94:1.03)+FVector(0,0,-.35));
                const FVector V=P+S*(Dir*.78+FVector(0,0,(J%7%2?.34:.58)));
                if(J){
                    Raw(Low,E,Prev,A);
                    Raw(Prev,E,V,J%2?A:B);
                    Raw(Prev,V,Prior,B);
                    Raw(Prior,V,High,J%3?Top:B);
                }
                Prev=E;Prior=V;
            }
        };
        int Index10=0;
        for(auto& G:Woods10()){
            int Slot=Index10++;if(Slot>=Woods10().Num()-4)break;
            const FVector P=G.Root();const float R=G.R;
            if(!Fixed){
                if(((P-Eye)|Gaze)<-2.2*R||FVector::DistSquared2D(Eye,P)>FMath::Square(1500.+R))continue;
                for(int J=0;J<14;J+=D.Eco?4:2){
                    const FVector V=Unit10(360.f*J/14+Slot*22);
                    const FVector M=P+V*(R*.76f);
                    const FVector Off=P+V*(R*1.12f);
                    if(FVector::Dist2D(Eye,M)>1500)continue;
                    const FVector Axis(-V.Y,V.X,0);
                    for(int K=-2;K<=2;K++){
                        const FVector L=Off+Axis*K*10;
                        const FVector Tip=L+V*24+Axis*K*12+FVector(0,0,37+K*7+4*FMath::Sin(Now*2+J));
                        Raw(L,L+Axis*13+FVector(0,0,29),Tip,0x4D9235);
                        Raw(L,Tip,L-Axis*10+FVector(0,0,26),0x99C847);
                    }
                }
                continue;
            }
            Flora.Initialize(Slot*331+7609+Seed);
            const bool Pale=Slot%4==1||Slot==6;
            const bool Ochre=Slot==0||Slot%5==2;
            const uint32 Deep=Ochre?0x72461D:0x164D47,Mid=Ochre?0xCB6621:0x28715B,Top=Ochre?0xFFBC37:0x66AB57;
            Crown(P+FVector(0,0,.35*R),FVector(R*.99,R*.99,FMath::Max(116.f,.73f*R)),0x283E42,0x435C56,0x78955C,Slot*16);
            for(int J=0;J<(R>180?5:3);++J){
                const FVector A=P+Unit10(76*J+Slot*51)*(R*(J?.64:.13));
                const float H=Flora.FRandRange(535,896)+(R-110)*.76f;
                const float W=Flora.FRandRange(19,36);
                const FVector Beam=FVector(-1,.57,0).GetSafeNormal2D();
                const FVector Cross(-Beam.Y,Beam.X,0);
                FVector Root=A+FVector(0,0,.56);
                FVector End=Root+Beam*H*.57;
                Raw(Root-Cross*W,Root+Cross*W,End,0x39684B);
                Raw(Root-Cross*W,End,End-Cross*W*1.5,0x39684B);
                D.Cyl(A+FVector(0,0,H*.44f),W,H*.9f,Pale?0xF8EBC9:0x714935,7);
                if(Pale)for(int K=0;K<6;K++){
                    D.Cyl(A+FVector(0,0,108+K*67),W+1,5,0x463B31,7);
                }
                for(int K:{-1,1}){
                    const float Yaw=J*131+Slot*51+90*K;
                    const FVector Arm=Unit10(Yaw);
                    const FVector Q=A+FVector(0,0,H*.4f+52*K);
                    D.Box(Q+Arm*64+FVector(0,0,49),FVector(173,W*.81,W*.71),Pale?0xEBD4B5:0x5B3929,Yaw,37);
                    Crown(Q+Arm*143+FVector(0,0,134),FVector(164,160,111),Deep,Mid,Top,Yaw);
                }
                Crown(A+FVector(0,0,H*.90f),FVector(226,222,240),Deep,Mid,Top,J*70);
            }
            for(int J=0;J<14;++J){
                const FVector V=Unit10(360.f*J/14+Slot*22);
                const float H=Flora.FRandRange(95,141);
                const FVector M=P+V*(R*.76f);
                Crown(M+FVector(0,0,H*.52),FVector(R*.34,R*.34,H*.79),0x174938,0x35763A,J%2?0x87B73E:0x64AB36,J*30);
                if(J%3==0)Crown(M+FVector(0,0,H*1.28),FVector(R*.22,R*.22,H*.56),0x14533C,0x347947,0x67A438,J*45);
                const FVector Off=P+V*(R*1.12f);
                Raw(P+V*(R*.6)+FVector(0,0,.9),Off+FVector(-V.Y,V.X,0)*39+FVector(0,0,.9),Off+FVector(V.Y,-V.X,0)*39+FVector(0,0,.9),0x386439);

            }
        }
    }
    static void DrawTrail10(FDesk& D,const TArray<FVector>& Path,FVector Eye,float T,bool Glow,FVector Gaze,bool NewTrail,int End11){
        // Toe pads orient the trail even without the optional listening aid.
        for(int J=1;J<End11;J++){
            FVector R=Path[J]-Path[J-1];R.Z=0;
            const int Steps=FMath::Max(1,FMath::RoundToInt(R.Size()/113.f));
            FVector A=R.GetSafeNormal2D(),B(-A.Y,A.X,0);
            for(int K=0;K<Steps;++K){
                FVector L=Path[J-1]+R*((K+.45f)/Steps)+B*((K+J)%2?11:-11);
                const float Range=FVector::Dist2D(Eye,L);
                if(Range>1420||Range<54||((L-Eye)|Gaze)<-30)continue;
                if(!Glow&&!NewTrail&&FMath::Abs(L.X+3540)<345)continue;
                if(!Glow&&Range>700&&K%2)continue;
                auto Pad=[&](float U,float V,float W,float H,float Z,uint32 C){
                    FVector P=L+A*U+B*V+FVector(0,0,Z);
                    FVector Old=P+A*H;
                    for(int I=1;I<=8;I++){
                        float Theta=PI*I*.25f;
                        FVector Next=P+A*(H*FMath::Cos(Theta))+B*(W*FMath::Sin(Theta));
                        const int N=D.Vertices.Num();
                        D.Vertices.Append({P,Old,Next});D.Indices.Append({N,N+1,N+2});
                        FColor Col(C>>16,(C>>8)&255,C&255,255);
                        D.Colors.Append({Col,Col,Col});Old=Next;
                    }
                };
                Pad(0,0,24,36,1.65f,0x603B1F);
                Pad(0,0,22,34,2.f,Glow?0xFFA42F:0xB26A27);
                const uint32 Cream=Glow?0xFFFEBA:0xFFF0AC;
                Pad(-8,0,10,11,2.5f,Cream);
                for(int I:{-1,1}){
                    Pad(6,12*I,3.8f,6,2.5f,Cream);Pad(14,4.6*I,3.8f,6,2.5f,Cream);
                }
                if(Glow||K==1){
                    float H=FMath::Fmod(123+T*31+J*13+K*31,50.f);
                    D.Box(L+FVector(0,0,10+H),FVector(2,2,2.5)*(1.6-H/46),0xFFE590,T*90,T*110);
                }
            }
        }
    }
