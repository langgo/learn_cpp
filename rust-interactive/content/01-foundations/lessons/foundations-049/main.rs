fn main() {
    let original = 0.1f32;
    let wide = original as f64;
    let precise = 16_777_217.0f64;
    let huge = 1e40f64;
    println!("wide={wide:.17}");
    println!("rounded={:.0}", precise as f32);
    println!("narrow infinite={}", (huge as f32).is_infinite());
}
