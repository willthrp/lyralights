import sys

def rgbw_to_display_rgb(r, g, b, w, scale_to_fit=True, gamma=False):
    # 3000K warm white channel weights (normalized)
    k_r, k_g, k_b = 1.00, 0.71, 0.42

    out_r = r + w * k_r
    out_g = g + w * k_g
    out_b = b + w * k_b

    if scale_to_fit:
        max_val = max(out_r, out_g, out_b)
        if max_val > 255:
            scale = 255 / max_val
            out_r *= scale
            out_g *= scale
            out_b *= scale
    else:
        out_r = min(255, out_r)
        out_g = min(255, out_g)
        out_b = min(255, out_b)

    if gamma:
        out_r = ((out_r / 255) ** (1 / 2.2)) * 255
        out_g = ((out_g / 255) ** (1 / 2.2)) * 255
        out_b = ((out_b / 255) ** (1 / 2.2)) * 255

    return round(out_r), round(out_g), round(out_b)

def parse_and_print(values):
    if len(values) != 4:
        print("Please enter 4 integers: R G B W (0-255)")
        return
    try:
        r, g, b, w = (max(0, min(255, int(v.strip(",")))) for v in values)
    except ValueError:
        print("Invalid input. Use numbers between 0 and 255.")
        return

    dr, dg, db = rgbw_to_display_rgb(r, g, b, w)
    print(f"RGB: ({dr}, {dg}, {db})  |  Hex: #{dr:02X}{dg:02X}{db:02X}")

def main():
    # Allow passing values directly as CLI args: python3 rgbw_to_rgb.py 255 85 0 100
    if len(sys.argv) > 1:
        parse_and_print(sys.argv[1:])
        return

    # Otherwise, run an interactive loop
    print("RGBW to Display RGB Converter (3000K warm white). Type 'q' to quit.")
    while True:
        try:
            raw = input("Enter R G B W: ").strip()
            if raw.lower() in ("q", "quit", "exit"):
                break
            if raw:
                parse_and_print(raw.replace(",", " ").split())
        except (KeyboardInterrupt, EOFError):
            break

if __name__ == "__main__":
    main()