    // Everything is in centimetres, +X along the spine toward the nose. No temporal
    // state: rendering the same T and pose weights reproduces the shutter instant.
    static void WildFox10(FDesk& D,FVector Base,float Yaw10,float T,float Walk10,float Look10,float Leap10,float Run10,float Sniff10,float Gaze10,
                          int Action11=0,float Phase11=0)
    {
        using V10=FVector;
        const auto Turn10=FRotator(0,Yaw10,0).Quaternion();
        const V10 Z10(0,0,1);
        const auto Pos=[&](V10 P){return Base+Turn10.RotateVector(P*1.25);};
        // The caps really are triangles. Keep the faceted light of FDesk::Face
        // without submitting an extra vertex and a zero-area triangle per cap.
        const auto Cap11=[&](const V10& A,const V10& B,const V10& C,uint32 Dye){
            const V10 N=V10::CrossProduct(B-A,C-A).GetSafeNormal();
            FColor Shade=(Ink112(Dye)*float(.66+.29*N.Z-.18*N.Y+.11*N.X)).ToFColor(true);
            Shade.A=255;
            const int I=D.Vertices.Num();
            D.Vertices.Append({A,B,C});D.Colors.Append({Shade,Shade,Shade});D.Indices.Append({I,I+1,I+2});
        };
        // Sections taper from shoulder through foreleg to paw.
        const auto Link=[&](V10 A,V10 B,double R0,double R1,uint32 C){
            V10 N=(B-A).GetSafeNormal();
            V10 U=V10::CrossProduct(N,FMath::Abs(N.Z)>.9?V10(0,1,0):Z10).GetSafeNormal();
            U=Turn10.RotateVector(U)*1.25;N=Turn10.RotateVector(N);
            const V10 K=V10::CrossProduct(N,U);
            A=Pos(A); B=Pos(B);
            V10 P=A+U*R0,Q=B+U*R1;
            constexpr double Q45=.7071067811865475;
            constexpr double Arc[]={1,Q45,0,-Q45,-1,-Q45,0,Q45,1,Q45,0};
            for(int J=1;J<=8;++J){
                const V10 Ring=U*Arc[J]+K*Arc[10-J];
                const V10 L=A+Ring*R0,H=B+Ring*R1;
                D.Face(P,L,H,Q,C);
                if(R0>.2)Cap11(A,L,P,C);
                if(R1>.2)Cap11(B,Q,H,C);
                P=L;Q=H;
            }
        };
        // Axes of each oval stay aligned to its bone, including in profile.
        const auto Oval=[&](V10 Center,V10 Radii,uint32 C,double Pitch10=0.,double LocalYaw=0.,double Roll11=0.){
            const auto Rot=(Pitch10==0.&&LocalYaw==0.&&Roll11==0.)?Turn10:Turn10*FRotator(Pitch10,LocalYaw,Roll11).Quaternion();
            const V10 U=Rot.GetAxisX()*1.25*Radii.X,K=Rot.GetAxisY()*1.25*Radii.Y,H=Rot.GetAxisZ()*1.25*Radii.Z;
            const V10 O=Pos(Center);
            V10 Last[3]={O+U*.74-H*.71,O+U,O+U*.74+H*.71};
            // Choose segment count by bone size, so small joints and eye
            // highlights stay cheaper without toggling topology while moving.
            constexpr double C6[]={1,.5,-.5,-1,-.5,.5,1};
            constexpr double S6[]={0,.8660254,.8660254,0,-.8660254,-.8660254,0};
            constexpr double C10[]={1,.809017,.309017,-.309017,-.809017,-1,-.809017,-.309017,.309017,.809017,1};
            constexpr double S10[]={0,.587785,.951057,.951057,.587785,0,-.587785,-.951057,-.951057,-.587785,0};
            const bool Small=Radii.X<5.5;
            for(int J=1;J<=(Small?6:10);++J){
                const V10 Ring=U*(Small?C6[J]:C10[J])+K*(Small?S6[J]:S10[J]);
                const V10 Lo=O+Ring*.74-H*.71,M=O+Ring,Hi=O+Ring*.74+H*.71;
                Cap11(O-H,Lo,Last[0],C);
                D.Face(Last[0],Lo,M,Last[1],C);
                D.Face(Last[1],M,Hi,Last[2],C);
                Cap11(O+H,Last[2],Hi,C);
                Last[0]=Lo;Last[1]=M;Last[2]=Hi;
            }
        };
        constexpr uint32 Pearl=0xfff9e9, Cream=0xffe3b9, Jet=0x211e2b, Cocoa=0x522e2c,
                         Rust=0xd6441d, Fire=0xff6521, Honey=0xff9035;
        // The exposure stores a phase, not a mutable pose. Enter and leave
        // each action smoothly, with a readable hold in the middle.
        const double Beat=Phase11;
        const auto Rise=[&](double A,double B){
            const double U=FMath::Clamp((Beat-A)/(B-A),0.,1.);
            return U*U*(3.-2.*U);
        };
        const double Weight=Rise(0.,.24)*(1.-Rise(.80,1.));
        const double Drink=Action11==1?Weight:0.;
        const double Stalk=Action11==2?Weight:0.;
        const double Sleep=Action11==3?Weight:0.;
        const double Peek=Action11==4?Weight:0.;
        const double Free=1.-Drink-Stalk-Sleep-Peek;
        const double Lap=FMath::Sin(Beat*UE_DOUBLE_PI*9.);
        const double Crouch=Stalk*(1.-Rise(.30,.40)+.65*Rise(.58,.68)*(1.-Rise(.70,.87)));
        const double Pounce=Leap10;
        const double Dash=Run10*(1.-Pounce);
        const double Pace=Walk10*(1.-Pounce)*(1.-Dash)*Free;
        const double Hunt=Sniff10*(1.-Pounce)*(1.-Dash)*Free;
        const double Listen=Look10*(1.-Pounce)*(1.-Hunt)*(1.-Dash)*Free;
        const double Quiet=FMath::Max(0.,1.-Pace-Dash-Pounce);
        const double Inhale=FMath::Lerp(FMath::Sin(T*3.04),FMath::Sin(T*2.25),Sleep);
        const double Step10=T*9.7, Gallop=T*14.2;
        const double Bounce=-1.38*Pace*FMath::Cos(2.*Step10)
                          +Dash*(3.3+3.7*FMath::Sin(Gallop))+.68*Inhale*Quiet;
        const double LensYaw=FMath::UnwindDegrees(Gaze10-Yaw10);
        const double ReachYaw=FMath::Clamp(LensYaw,-68.,68.);
        const double Stance10=FMath::Clamp(ReachYaw/28.,-1.,1.)*Quiet*Free;
        const double Lean=Peek*FMath::Clamp(LensYaw/25.,-1.,1.);
        const double Gaze=ReachYaw*(.12*Quiet*Free+.85*Listen+.07*Pace)
                         +4.5*FMath::Sin(T*1.74)*Quiet*Free+11.*Hunt*FMath::Sin(T*4.)
                         +Drink*1.7*FMath::Sin(T*2.)+Stalk*10.*FMath::Sin(Beat*19.)
                         +Sleep*51.+Peek*FMath::Clamp(LensYaw,-82.,82.);
        const double Stretch10=Pounce*FMath::Sin(T*4.24);
        const double Wag=FMath::Sin(T*13.9)*Hunt;
        const double Nod=-5.+4.*Listen-39.*Hunt-8.*Pounce+1.5*Wag+1.8*Stretch10
                        +2.1*Inhale*Quiet*Free+Pace*1.4*FMath::Sin(2.*Step10-.4)
                        -Drink*(41.+1.65*Lap)-Sleep*7.+Peek*(13.+2.4*Inhale)
                        +Stalk*(6.+12.*Rise(.60,.85))-9.*Crouch;
        const double Roll=Sleep*13.+Peek*(13.*FMath::Sin(Beat*9.)+4.);
        const double H=30.+Bounce;
        const V10 Rump(-15.-3.*Pounce,0,H+.7-2.5*Hunt+3.1*Pounce+.78*Stretch10-15.8*Sleep-2.*Drink-5.*Crouch);
        const V10 Breast(15.+3.*Pounce-3.*Sleep,2.*Sleep+5.*Lean,H+1.5-7.8*Hunt-3.1*Pounce+1.1*Listen
                         -15.1*Sleep-10.*Drink-12.*Crouch+1.5*Peek);
        const V10 Head(29.+7.*Hunt+9.*Pounce+3.2*Dash-5.*Listen+9.*Drink-8.*Sleep-5.*Peek+4.*Crouch,
                       7.2*FMath::Sin(Gaze*UE_DOUBLE_PI/180.)+8.*Sleep+11.*Lean,
                       44.+4.1*Listen-22.1*Hunt-12.2*Pounce-5.2*Dash+Bounce*.72*(1.-Drink)+Wag*.56
                       -Drink*(22.65+.36*Lap)-26.4*Sleep+5.1*Peek-17.*Crouch);
        const auto HeadRot=FRotator(Nod,Gaze,Roll).Quaternion();
        const auto Skull=[&](double X,double Y,double Z){return Head+HeadRot.RotateVector(V10(X,Y,Z));};
        const auto Detail=[&](double X,double Y,double Z,double RX,double RY,double RZ,uint32 C,double Tilt=0.){
            Oval(Skull(X,Y,Z),V10(RX,RY,RZ),C,Nod+Tilt,Gaze,Roll);
        };

        // A continuous coat from shoulder to haunch, with the pale belly
        // following the spine as the animal folds down to track a scent.
        const double BodyRX[8]={-1.57,-1.22,-.85,-.38,.15,.76,1.13,1.49};
        const double BodyRY[8]={.1,8.8,11.6,10.35,10.,12.,10.3,.1};
        const double BodyRZ[8]={.1,10.2,13.4,12.9,12.1,14.5,13.5,.1};
        V10 Seam[12]={};
        for(int J=0;J<8;++J){
            const V10 P=(Rump+Breast)*.5+(Breast-Rump)*(.5*BodyRX[J]);
            V10 Row10[12];
            for(int K=0;K<12;++K){
                const double Rad=K*UE_DOUBLE_PI/6.;
                Row10[K]=Pos(P+V10(0,BodyRY[J]*FMath::Cos(Rad),BodyRZ[J]*FMath::Sin(Rad)));
            }
            for(int K=0;K<12;++K){
                const int M=(K+1)%12;
                const uint32 Tone10=(K==8||K==9)?Cream:(K==7||K==10)?0xef7030:
                                    (K==2||K==3)?0xeb4a1b:Fire;
                if(J)D.Face(Seam[K],Seam[M],Row10[M],Row10[K],Tone10);
            }
            for(int K=0;K<12;++K)Seam[K]=Row10[K];
        }

        // Brush with delayed motion along its length. The root moves first,
        // then the large white tip swings through on a slightly wider arc.
        const double Width10[10]={3.5,6.2,8.9,11.4,12.2,11.7,10.9,8.4,4.7,.08};
        V10 Brush11=Rump+V10(-4.,0.,4.);
        for(int J=0;J<10;++J){
            const double U=J/9.;
            const double Swish=FMath::Sin(T*3.56-U*2.1)*(14.-8.*Pounce)
                              +Pace*5.*FMath::Sin(Step10-U*3.)+Hunt*6.*FMath::Sin(7.*T-2.*U);
            const double Curl=FMath::Sin(U*UE_DOUBLE_PI);
            const double Lift=7.+11.*Listen+7.*Hunt+5.*FMath::Sin(T*2.47-1.9*U)+12.*Crouch+7.*Peek;
            V10 P=Rump+V10(-4.-50.*U,U*Swish,
                           4.+U*(Lift-4.)-13.8*Curl+Pounce*(15.*Curl+6.*U)+Dash*(9.*Curl-3.*U));
            double Bend=0.;
            if(Sleep>0.){
                // Integrate the tail tip from the root. Interpolating its end
                // points directly would send the brush through the abdomen.
                Bend=Sleep*UE_DOUBLE_PI*FMath::Min(1.,J*.25);
                const double MidBend=Sleep*UE_DOUBLE_PI*FMath::Clamp((J-.5)*.25,0.,1.);
                const double Len=(50.+19.*Sleep)/9.;
                if(J)Brush11+=V10(-Len*FMath::Cos(MidBend),Len*FMath::Sin(MidBend),0.);
                P.X=Brush11.X;
                P.Y=Brush11.Y+U*Swish*(1.-Sleep);
                P.Z=FMath::Lerp(P.Z,17.8-5.*Curl+1.4*U*Inhale,Sleep);
            }
            const V10 Tangent(-FMath::Cos(Bend),FMath::Sin(Bend),0.);
            const V10 Cross(-Tangent.Y,Tangent.X,0.);
            V10 Row10[12];
            for(int K=0;K<12;++K){
                const double Rad=K*UE_DOUBLE_PI/6.;
                const double Lock10=J==6?((K%2)?-2.9:1.4):0.;
                Row10[K]=Pos(P-Tangent*Lock10+Cross*(Width10[J]*FMath::Cos(Rad))+Z10*(Width10[J]*FMath::Sin(Rad)));
            }
            if(J)for(int K=0;K<12;++K){
                const int M=(K+1)%12;
                const uint32 Tone10=J>=7?Pearl:(K>=7&&K<=10)?Rust:(J<4?0xe94618:Fire);
                D.Face(Seam[K],Seam[M],Row10[M],Row10[K],Tone10);
            }
            for(int K=0;K<12;++K)Seam[K]=Row10[K];
        }

        // A white ruff, pointed cheek locks and a darker bridge of the nose.
        Link(Breast,Head,12.15,10.8,Fire);
        Link(Skull(1.,0,-5.),Breast+V10(5.,0,-14.+3.*Sleep),11.4,3.95,Pearl);
        Oval(Breast+V10(6.8,0,-4.),{9.05,10.65,11.72},Pearl,9.-15.*Hunt);
        Detail(0.,0.,0.,14.5,13.7,13.2,Honey);
        Detail(8.,0.,1.5,10.3,9.6,7.8,Fire,-13.);
        Detail(11.,0.,-5.,10.3,7.5,5.,Pearl,4.);
        Detail(16.,0.,-4.9,6.1,6.7,1.15,Cocoa,5.);
        Detail(15.,0.,-3.,7.,6.8,3.,Pearl,5.);
        Detail(14.,0.,-.75,7.95,4.6,3.85,Fire,-8.);
        Detail(21.1,0.,-1.9+.38*Wag,3.45,4.45,3.15,Jet);
        Detail(23.05,0.,-.1+.38*Wag,1.02,2.25,.73,0x86717a);
        if(Drink>.001){
            const double Sip=Rise(.21,.26)*(1.-Rise(.78,.83));
            Detail(18.+Sip*1.6,-.2,-6.-Sip*(.9+.68*Lap),3.2,2.75,1.29,0xff8392,-15.);
            // Two crests propagate out from the muzzle on the pool surface.
            if(Sip>0.)for(int R=0;R<2;++R){
                const double U=FMath::Frac(Beat*4.5+R*.5);
                const double Radius=(1.+13.*U)*Sip;
                const double Width=.93*(1.-U)*Sip;
                const V10 Origin=Pos({50,0,1.18});
                V10 A(1,0,0);
                for(int I=1;I<=16;++I){
                    const double Phi=I*UE_DOUBLE_PI/8.;
                    const V10 B(FMath::Cos(Phi),FMath::Sin(Phi),0.);
                    D.Face(Origin+A*Radius,Origin+A*(Radius+Width),Origin+B*(Radius+Width),Origin+B*Radius,0xc6ffef);
                    A=B;
                }
            }
        }
        if(Stalk>.001){
            // A blue butterfly lifts away just as the fox lands. The flight
            // height is measured from the meadow, independent of the jump.
            const double Fly=Rise(.38,.84);
            const V10 M=Pos({77.-21.*Rise(.12,.40)+28.*Fly,11.*FMath::Sin(Beat*19.)+21.*Fly,
                             16.+8.*FMath::Sin(Beat*17.)+59.*Fly})-Z10*Base.Z;
            const double Flap=.79+.61*FMath::Sin(T*27.);
            const V10 Forward=Turn10.GetAxisX()*Stalk;
            for(double S:{-1.,1.}){
                const V10 Wing=(Turn10.GetAxisY()*(S*FMath::Cos(Flap))+Z10*FMath::Sin(Flap))*Stalk;
                const V10 Tip=M+Wing*12.+Forward*7.;
                D.Face(M-Forward*2.,M+Forward*4.,Tip,M+Wing*10.,0x0a449c);
                D.Face(M-Forward*2.,M+Wing*10.,M+Wing*8.-Forward*7.,M-Forward*5.,0x50cbff);
                Cap11(M+Wing*4.+Z10*.14,M+Wing*9.+Forward*5.+Z10*.14,M+Wing*8.+Z10*.14,Pearl);
            }
        }

        // A folded ear with an inset lining. The back and front have different
        // colours and share a single edge so the silhouette survives a turn.
        const auto Ear=[&](V10 A,V10 B,double Width,uint32 Fur,uint32 Inner){
            const V10 Along=B-A;
            const V10 Wide=V10::CrossProduct(Along,V10(1,0,0)).GetSafeNormal()*Width;
            const V10 Front=V10::CrossProduct(Wide,Along).GetSafeNormal()*(Width*.48);
            const auto HV=[&](V10 P){return Pos(Skull(P.X,P.Y,P.Z));};
            const V10 Edge[6]={A,A+Along*.28+Wide*.96,A+Along*.67+Wide*.77,
                                B,A+Along*.67-Wide*.77,A+Along*.28-Wide*.96};
            const V10 Mid=A+Along*.43;
            for(int J=0;J<6;++J){
                const V10 L=Edge[J],R=Edge[(J+1)%6];
                const V10 P=Mid+(L-Mid)*.67+Front*.65,Q=Mid+(R-Mid)*.67+Front*.65;
                D.Face(HV(L),HV(R),HV(Q),HV(P),Fur);
                Cap11(HV(P),HV(Q),HV(Mid+Front*.34),Inner);
                Cap11(HV(R),HV(L),HV(Mid-Front),Fur);
            }
        };

        const double Blink10=FMath::Pow(FMath::Max(0.,FMath::Cos(2.41*T+2.8)),105.);
        const double Lid=(1.-.94*Quiet*(1.-Listen)*Blink10)*(1.-Sleep)*(1.-.26*Drink);
        for(double S:{-1.,1.}){
            const double Twitch=FMath::Pow(FMath::Max(0.,FMath::Sin(3.6*T+S*1.5)),14.)*(1.+Peek-.67*Sleep);
            Ear({-2.,5.2*S,5.}, {-6.-12.*Pounce-5.*Dash+5.*Hunt-3.*Twitch-9.*Sleep+4.*Peek,
                (15.8-4.*Listen+4.*Twitch+4.*Sleep-5.*Peek-2.*Crouch)*S,
                25.8+1.2*S*Inhale-6.*Pounce-4.*Dash-11.*Sleep+3.*Peek},7.8,Jet,0xffaa83);
            Link(Skull(1,8.*S,-3.),Skull(-10,19.5*S,-.5),7.3,.16,Pearl);
            Link(Skull(3,8.*S,-4.),Skull(-7,17.8*S,-8.),6.4,.17,Pearl);
            Link(Skull(1,9.*S,1.7),Skull(-10,16.6*S,4.8),4.95,.12,Fire);
            Link(Skull(9.,6.5*S,-4.4),Skull(1.,12.*S,-4.),4.25,3.4,Pearl);
            if(Lid<.22){
                const V10 ArcMid=Skull(10.95,9.8*S,1.4);
                Link(Skull(13.4,5.55*S,2.92),ArcMid,.35,.87,Jet);
                Link(ArcMid,Skull(6.38,12.91*S,2.84),.87,.35,Jet);
            }else{
                Detail(9.25,8.36*S,2.1,4.35,2.95,4.25*Lid,Cocoa,6.);
                Detail(9.9,8.98*S,2.18,3.44,2.86,3.66*Lid,0x251926,6.);
                Detail(10.52,9.56*S,1.83,2.91,2.51,3.04*Lid,0xee8b25);
                Detail(11.06,9.91*S,2.28,2.32,2.17,2.86*Lid,0x161728);
                if(Lid>.4){
                    Detail(12.68,10.90*S,3.75,1.06,1.12,1.18,0xffffff);
                    Detail(12.7,10.91*S,1.4,.44,.49,.45,0xffebc5);
                }
            }
            Detail(9.,8.16*S,7.+.6*Listen+.93*Peek-.86*Sleep,3.16,1.41,1.22,0xffdd90,7.);

            // Walk is a diagonal trot. At speed, the hind pair gather and
            // drive together. During the dive all four paws extend, keeping
            // a stagger in the wrists so they read from either side.
            for(double D10:{-1.,1.}){
                const bool Fore=D10>0.;
                const double Phase10=Step10+(Fore?0.:UE_DOUBLE_PI)+(S>0.?0.:UE_DOUBLE_PI);
                const double Gallop10=Gallop+(Fore?0.:2.3)+S*.57;
                const double Swing=Pace*13.5*FMath::Sin(Phase10)+Dash*17.*FMath::Sin(Gallop10);
                const double Lift=Pace*7.8*FMath::Max(0.,FMath::Cos(Phase10))
                                 +Dash*13.*FMath::Max(0.,FMath::Cos(Gallop10));
                const V10 Hip=(Fore?Breast:Rump)+V10(0.,6.2*S,0.);
                const double Fold=Fore?13.*Sleep+10.*Drink+8.*Crouch:11.*Sleep-4.*Drink-6.*Crouch;
                const V10 Ground(Hip.X+Swing-Stance10*S*4.3+Hunt*D10*3.+Fold,
                                 (7.4+2.6*Drink-2.*Sleep)*S+(Fore?4.5*Lean:0.),3.68+Lift);
                const V10 Dive=Hip+V10((Fore?34.+S*6.:-27.+S*6.),1.7*S,(Fore?-13.2-S*3.5:-10.+S*5.))
                                 +V10(1.1*Stretch10,0.,D10*S*1.75*Stretch10);
                const V10 Paw=Ground+(Dive-Ground)*Pounce;
                const V10 Knee=Hip+(Paw-Hip)*.41+V10((Fore?-4.5:6.)*(1.-Pounce),0,1.28*Pounce);
                const V10 Ankle=Hip+(Paw-Hip)*.73+V10((Fore?1.:-5.)*(1.-Pounce),0,(Fore?1.:0.)+1.3*Pounce);
                Link(Hip,Knee,Fore?6.25:8.2,4.82,Fire);
                Oval(Hip,{Fore?6.95:8.8,Fore?6.3:7.45,Fore?8.9:10.8},Fire,Fore?-15.:18.);
                Oval(Knee,{5.15,5.15,5.15},Rust);
                Link(Knee,Ankle,4.3,3.28,Cocoa);
                Link(Knee+(Ankle-Knee)*.34,Ankle,4.08,3.34,Jet);
                Oval(Ankle,{3.43,3.43,3.43},Jet);
                Link(Ankle,Paw,3.37,2.3,Jet);
                const double Tilt10=(Fore?-22.*Pounce:11.*Pounce)+6.*S*Stretch10;
                Oval(Paw+V10(1.05,0,0),{5.05,3.64,3.68},Jet,Tilt10);
                Oval(Paw+V10(3.45,S*1.43,-.59),{2.94,1.98,2.44},0x382737,Tilt10);
            }
        }
    }
