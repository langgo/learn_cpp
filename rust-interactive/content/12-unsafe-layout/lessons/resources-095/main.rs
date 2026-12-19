fn main() {
    let bits: u32 = 0x3f80_0000;
    // SAFETY: u32/f32均四字节，源已初始化，f32接受这次完整位模式；优先用from_bits。
    let float = unsafe { std::mem::transmute::<u32, f32>(bits) };
    let safe = f32::from_bits(bits);
    println!("float={float} safe={safe}");
    let value = 1.0_f32;
    println!("bits={:08x}", value.to_bits());
}
