import pandas as pd
import numpy as np


def find_best_shift(y_ref, y_sim, max_shift=200):
    best_shift = 0
    best_error = np.inf

    for shift in range(-max_shift, max_shift + 1):
        if shift > 0:
            y_ref_cut = y_ref[:-shift]
            y_sim_cut = y_sim[shift:]
        elif shift < 0:
            y_ref_cut = y_ref[-shift:]
            y_sim_cut = y_sim[:shift]
        else:
            y_ref_cut = y_ref
            y_sim_cut = y_sim

        if len(y_ref_cut) < 10:
            continue

        rmse = np.sqrt(np.mean((y_ref_cut - y_sim_cut) ** 2))

        if rmse < best_error:
            best_error = rmse
            best_shift = shift

    return best_shift


def compute_nrmse_with_alignment(file_ref, file_sim, eps=1e-12):
    df_ref = pd.read_csv(file_ref)
    df_sim = pd.read_csv(file_sim)

    if not np.allclose(df_ref.iloc[:, 0], df_sim.iloc[:, 0], rtol=1e-9, atol=1e-12):
        raise ValueError("时间列不一致")

    common_vars = set(df_ref.columns[1:]).intersection(df_sim.columns[1:])
    if not common_vars:
        raise ValueError("没有公共变量")

    results = {}

    for var in common_vars:
        y_ref = df_ref[var].values
        y_sim = df_sim[var].values

        shift = find_best_shift(y_ref, y_sim)

        if shift > 0:
            y_ref_cut = y_ref[:-shift]
            y_sim_cut = y_sim[shift:]
        elif shift < 0:
            y_ref_cut = y_ref[-shift:]
            y_sim_cut = y_sim[:shift]
        else:
            y_ref_cut = y_ref
            y_sim_cut = y_sim

        rmse = np.sqrt(np.mean((y_ref_cut - y_sim_cut) ** 2))
        denom = (y_ref.max() - y_ref.min()) + eps
        nrmse = rmse / denom

        results[var] = {
            "nrmse": nrmse,
            "shift": shift
        }

    return results

if __name__ == "__main__":
    avg_nrmse = np.mean([info['nrmse'] for info in scores.values()])
    print(f"\n平均 NRMSE: {avg_nrmse:.6f}")