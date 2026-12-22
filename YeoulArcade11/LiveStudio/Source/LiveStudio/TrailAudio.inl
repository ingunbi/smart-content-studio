#pragma once

#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWaveProcedural.h"
#include "UObject/StrongObjectPtr.h"

// Short mono field cues, generated on first use. The game thread caches only
// immutable PCM. Each playback gets its own FIFO because the mixer drains it.
struct FTrailAudio10
{
private:
    static constexpr int32 Rate = 24000;
    static constexpr float Tau = 6.28318530718f;
    TWeakObjectPtr<UAudioComponent> Voices[4];

    static float Ease(float X)
    {
        X = FMath::Clamp(X, 0.f, 1.f);
        return X * X * (3.f - 2.f * X);
    }

    static float Window(float T, float End, float Attack, float Tail)
    {
        return Ease(T / Attack) * Ease((End - T) / Tail);
    }

    static float Puff(float T, float Centre, float Width)
    {
        const float X = (T - Centre) / Width;
        return FMath::Exp(-X * X);
    }

    static void Render(int Id, TArray<int16>& Output)
    {
        static constexpr float Seconds[] = { .70f, .52f, .43f, .16f };
        static constexpr float Peak[] = { .63f, .55f, .38f, .41f };
        const int32 Count = FMath::RoundToInt(Seconds[Id] * Rate);
        TArray<float> Mix;
        Mix.SetNumZeroed(Count);
        FRandomStream Rng(7843 + 193 * Id);
        float Phase = 0.f, Fast = 0.f, Mid = 0.f, Bass = 0.f, Drift = 0.f;
        float PeakSample = .0001f;

        for (int32 I = 0; I < Count; ++I)
        {
            const float T = float(I) / Rate;
            const float White = 2.f * Rng.FRand() - 1.f;
            Fast += .73f * (White - Fast);
            Mid += .26f * (White - Mid);
            Bass += .064f * (White - Bass);
            Drift += .013f * (White - Drift);
            const float Air = Fast - Mid;
            const float Body = Mid - Bass;
            float Value = 0.f;

            if (Id == 0)
            {
                // A little double yip. Two different attacks, uneven vocal
                // harmonics and breath around a gently falling second call.
                const bool Reply = T >= .34f;
                const float U = Reply ? T - .34f : T;
                const float Form = Reply
                    ? 567.f + 161.f * Ease(U / .06f) - 230.f * Ease((U - .054f) / .237f)
                    : 478.f + 357.f * Ease(U / .058f) - 258.f * Ease((U - .066f) / .18f);
                const float Hz = Form + 14.f * FMath::Sin(Tau * 18.f * U) + 87.f * Drift;
                Phase += Tau * Hz / Rate;
                const float Breath = Window(U, .311f, .014f, .137f);
                const float Call = Window(U, Reply ? .273f : .257f, Reply ? .031f : .019f, .148f);
                const float Trill = .91f + .055f * FMath::Sin(Tau * 34.f * U) + .22f * Drift;
                const float Voice = .59f * FMath::Sin(Phase)
                    + (.23f + .22f * Puff(U, .067f, .060f)) * FMath::Sin(2.f * Phase + .6f)
                    + .145f * FMath::Sin(3.f * Phase + .93f)
                    + .068f * FMath::Sin(4.f * Phase + 2.f);
                Value = (Reply ? .57f : 1.f) * (Trill * Call * Voice
                    + Breath * (.23f * Body + .104f * Air)
                    + .37f * Puff(U, .021f, .013f) * Air);
            }
            else if (Id == 1)
            {
                // Blades brushing in two overlapping swishes. Separate slow
                // body noise and bright, irregular little snaps at the tips.
                const float Leaves = Puff(T, .085f, .056f) + .77f * Puff(T, .274f, .095f)
                    + .32f * Puff(T, .399f, .060f);
                const float Stems = Puff(T, .052f, .004f) + .74f * Puff(T, .121f, .009f)
                    + .81f * Puff(T, .252f, .006f) + .46f * Puff(T, .347f, .012f);
                const float Flutter = .84f + .14f * FMath::Sin(Tau * T * 29.f) + .77f * Drift;
                Value = Leaves * Flutter * (.68f * Air + .9f * Body + .51f * Bass)
                    + .35f * Stems * (White - Fast);
            }
            else if (Id == 2)
            {
                // A clear rising whistle followed by a shorter downward answer.
                const bool Reply = T >= .19f;
                const float U = Reply ? T - .19f : T;
                const float Hz = (Reply ? 2960.f - 863.f * Ease(U / .106f)
                    : 1835.f + 817.f * Ease(U / .14f)) + 49.f * FMath::Sin(Tau * U * 24.f);
                Phase += Tau * Hz / Rate;
                const float Chirp = Window(U, Reply ? .131f : .152f, .024f, .066f);
                Value = (Reply ? .69f : 1.f) * Chirp *
                    (FMath::Sin(Phase) + .052f * FMath::Sin(2.f * Phase) + .042f * Air);
            }
            else
            {
                // Motor winds up, brakes, then a quiet mechanical end stop.
                const float Spin = Window(T, .129f, .029f, .044f);
                const float Teeth = .78f + .22f * FMath::Sin(Tau * 67.f * T);
                Phase += Tau * (167.f + 146.f * Spin + 13.f * Drift) / Rate;
                Value = Spin * Teeth * (.23f * FMath::Sin(Phase) + .10f * FMath::Sin(3.f * Phase)
                    + .57f * Body + .095f * Air)
                    + (.22f * Puff(T, .015f, .005f) + .51f * Puff(T, .132f, .004f)) * (Air + Body);
            }

            // Quiet, short reflections in the clearing. Apply edge ramps even
            // on the noise-only sounds and leave both PCM endpoints at zero.
            if (Id == 0 || Id == 2)
            {
                if (I >= 733) Value += .103f * Mix[I - 733];
                if (I >= 1571) Value += .057f * Mix[I - 1571];
            }
            Value *= Window(T, float(Count - 1) / Rate, .005f, .024f);
            Mix[I] = Value;
            PeakSample = FMath::Max(PeakSample, FMath::Abs(Value));
        }

        Output.SetNumUninitialized(Count);
        const float Scale = 32767.f * Peak[Id] / PeakSample;
        for (int32 I = 0; I < Count; ++I)
        {
            Output[I] = static_cast<int16>(FMath::RoundToInt(Scale * Mix[I]));
        }
    }

public:
    // Id 0 = fox, 1 = grass, 2 = bird, 3 = lens.
    void Play(UObject* Context, int Id, float Gain, float Pitch)
    {
        if (!IsInGameThread() || !IsValid(Context) || Id < 0 || Id >= 4 ||
            !FMath::IsFinite(Gain) || !FMath::IsFinite(Pitch) || Gain <= 0.f)
        {
            return;
        }

        static TArray<int16> Samples[4];
        TArray<int16>& PCM = Samples[Id];
        if (PCM.IsEmpty()) Render(Id, PCM);

        const float Speed = FMath::Clamp(Pitch, .5f, 2.f);
        const float Length = float(PCM.Num()) / Rate;
        TStrongObjectPtr<USoundWaveProcedural> Wave(
            NewObject<USoundWaveProcedural>(GetTransientPackage(), NAME_None, RF_Transient));
        Wave->NumChannels = 1;
        Wave->SetSampleRate(Rate);
        Wave->Duration = Length;
        Wave->bLooping = false;
        Wave->QueueAudio(reinterpret_cast<const uint8*>(PCM.GetData()), PCM.Num() * int32(sizeof(int16)));

        // The registered component now references the wave through its Sound
        // UPROPERTY. Neither the component nor its queue belongs to FWorlds.
        UAudioComponent* Voice = UGameplayStatics::CreateSound2D(Context, Wave.Get(),
            FMath::Min(Gain, 1.5f), Speed, 0.f, nullptr, false, true);
        if (!Voice) return;
        if (UAudioComponent* Previous = Voices[Id].Get()) Previous->FadeOut(.012f, 0.f);
        Voices[Id] = Voice;
        Voice->bStopWhenOwnerDestroyed = true;
        Voice->Play();
        // An empty procedural FIFO keeps supplying silence. Explicitly stop
        // on the audio clock so auto-destruction also works after a game reset.
        Voice->StopDelayed(Length / Speed + .065f);
    }

    void Stop()
    {
        for (auto& Handle : Voices)
        {
            if (UAudioComponent* Voice = Handle.Get()) Voice->Stop();
            Handle.Reset();
        }
    }
};
