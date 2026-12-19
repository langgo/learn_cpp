fn main() {
    let wide = 300u16;
    let narrow = wide as u8;
    let signed = -1i8;
    println!("narrow={narrow}");
    println!("same={} extended={}", signed as u8, signed as i16);
}
