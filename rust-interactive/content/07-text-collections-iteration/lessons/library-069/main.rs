fn main() {
    let mut values = [f64::NAN, 2.0, 0.0, -0.0, -1.0];
    println!("partial={:?}", f64::NAN.partial_cmp(&0.0));
    values.sort_by(f64::total_cmp);
    for value in values {
        if value.is_nan() {
            println!("NaN");
        } else if value == 0.0 {
            let display = 0.0_f64;
            println!("zero={value:.1} display={display:.1} zero_negative={}", value.is_sign_negative());
        } else {
            println!("finite={value}");
        }
    }
}
