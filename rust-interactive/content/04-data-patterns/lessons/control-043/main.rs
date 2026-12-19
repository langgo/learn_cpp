fn main() {
    let expected = 7;
    let actual = 3;
    let chosen = match actual {
        0 => 0,
        expected => expected,
    };
    println!("chosen={} outer={}", chosen, expected);
}
