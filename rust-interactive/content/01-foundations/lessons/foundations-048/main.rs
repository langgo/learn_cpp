fn main() {
    let integer = 16_777_217u32;
    let floating = integer as f32;
    println!("integer={integer} floating={floating:.0}");
    println!("back={}", floating as u32);
    println!("huge infinite={}", (u128::MAX as f32).is_infinite());
}
