import os

PROFILES_DIR = "profiles"
os.makedirs(PROFILES_DIR, exist_ok=True)

GAMES = {
    "CUSA00419": "Grand Theft Auto V",
    "CUSA15090": "Need for Speed Heat",
    "CUSA08609": "Mevcut Test Oyunu",
}

def load_profile(title_id):
    path = os.path.join(PROFILES_DIR, f"{title_id}.cfg")
    cfg = {"enabled": 0, "multiplier": 2, "flow_scale": 35}
    if os.path.exists(path):
        with open(path, "r", encoding="utf-8") as f:
            for line in f:
                if "=" in line:
                    k, v = line.strip().split("=", 1)
                    if k in cfg and v.isdigit():
                        cfg[k] = int(v)
    return cfg

def save_profile(title_id, cfg):
    path = os.path.join(PROFILES_DIR, f"{title_id}.cfg")
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"enabled={cfg['enabled']}\n")
        f.write(f"multiplier={cfg['multiplier']}\n")
        f.write(f"flow_scale={cfg['flow_scale']}\n")
    print(f"\n[KAYDEDILDI] {title_id} -> {path}")

def main():
    while True:
        print("\n=== PS4_FG Profil Yoneticisi (GNMSCALE Tarzi) ===")
        keys = list(GAMES.keys())
        for idx, tid in enumerate(keys, 1):
            cfg = load_profile(tid)
            durum = "ACIK" if cfg["enabled"] else "KAPALI"
            print(f"{idx}. {tid} - {GAMES[tid]} [{durum} | {cfg['multiplier']}x | flow={cfg['flow_scale']}%]")
        print("0. Cikis")

        secim = input("\nOyun secin (0-3): ").strip()
        if secim == "0":
            break
        if not secim.isdigit() or not (1 <= int(secim) <= len(keys)):
            print("Gecersiz secim.")
            continue

        tid = keys[int(secim) - 1]
        cfg = load_profile(tid)

        while True:
            durum = "ACIK" if cfg["enabled"] else "KAPALI"
            print(f"\n--- {tid} ({GAMES[tid]}) ---")
            print(f"1. Patch Enabled degistir (Su an: {durum})")
            print(f"2. Carpan degistir (Su an: {cfg['multiplier']}x)")
            print(f"3. Flow Scale degistir (Su an: {cfg['flow_scale']}%)")
            print("4. Kaydet ve geri don")
            alt = input("Secim: ").strip()

            if alt == "1":
                cfg["enabled"] = 0 if cfg["enabled"] else 1
            elif alt == "2":
                yeni = input("Yeni carpan (2-10): ").strip()
                if yeni.isdigit() and 2 <= int(yeni) <= 10:
                    cfg["multiplier"] = int(yeni)
            elif alt == "3":
                yeni = input("Yeni Flow Scale (10-100): ").strip()
                if yeni.isdigit() and 10 <= int(yeni) <= 100:
                    cfg["flow_scale"] = int(yeni)
            elif alt == "4":
                save_profile(tid, cfg)
                break

if __name__ == "__main__":
    main()
