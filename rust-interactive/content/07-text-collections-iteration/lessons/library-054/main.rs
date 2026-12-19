fn main() {
    let values = [10, 11, 12, 13];
    let source_positions: Vec<(usize, i32)> = values.into_iter().enumerate()
        .filter(|(_, value)| value % 2 == 0).collect();
    let result_positions: Vec<(usize, i32)> = values.into_iter()
        .filter(|value| value % 2 == 0).enumerate().collect();
    println!("source={source_positions:?}");
    println!("result={result_positions:?}");

}
