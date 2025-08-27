function [S, f, t] = spectrogram(signal, sampling_rate, window_size)
    signal_length = length(signal);
    num_windows = floor(signal_length / window_size);
    fft_size = 2 * window_size;
    freq_bins = fft_size / 2;
    S = zeros(freq_bins, num_windows);

    for i = 1:num_windows
        start_idx = (i-1) * window_size + 1;
        end_idx = start_idx + window_size - 1;
        window_data = signal(start_idx:end_idx);
        windowed_data = window_data .* hanning(window_size);
        fft_result = fft(windowed_data, fft_size);
        S(:, i) = abs(fft_result(1:freq_bins));
    end

    f = (0:freq_bins-1)' * (sampling_rate / fft_size);
    t = (0:num_windows-1)' * (window_size / sampling_rate);
end
