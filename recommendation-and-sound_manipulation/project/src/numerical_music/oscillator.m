function osc = oscillator(freq, fs, dur, A, D, S, R)
    tot_smpl = floor(dur * fs);
    t = (0:tot_smpl-1)' / fs;
    sine_wave = sin(2 * pi * freq * t);




    

    %NR DE smpl:
    attack_smpl = floor(A * fs);
    decay_smpl = floor(D * fs);
    release_smpl = floor(R * fs);
    sustain_smpl = tot_smpl - (attack_smpl + decay_smpl + release_smpl);




    if sustain_smpl < 0
        sustain_smpl = 0;
    end

    attack_env = linspace(0, 1, attack_smpl)';
    decay_env = linspace(1, S, decay_smpl)';
    sustain_env = S * ones(sustain_smpl, 1);
    release_env = linspace(S, 0, release_smpl)';
    envelope = [attack_env; decay_env; sustain_env; release_env];

    N = length(sine_wave);
    M = length(envelope);

    if M < N
        envelope = [envelope; zeros(N - M, 1)];
    elseif M > N
        envelope = envelope(1:N);
    end

    osc = sine_wave .* envelope;
end
