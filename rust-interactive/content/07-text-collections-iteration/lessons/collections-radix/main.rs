fn main() {
    for code in ["010", "+12", "0x10", "0XFFFF", "0x10000"] {
        let value = if let Some(hex) = code.strip_prefix("0x").or_else(|| code.strip_prefix("0X")) {
            u16::from_str_radix(hex, 16)
        } else { code.parse::<u16>() };
        println!("{code} number={:?}", value.ok());
    }
}
