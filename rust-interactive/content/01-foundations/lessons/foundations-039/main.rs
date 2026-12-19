fn main() {
    let usual = 2 + 3 * 4;
    let grouped = (2 + 3) * 4;
    println!("usual={usual} grouped={grouped}");

    let negate_square = -2_i32.pow(2);
    let square_negative = (-2_i32).pow(2);
    println!("negate_square={negate_square} square_negative={square_negative}");
}
