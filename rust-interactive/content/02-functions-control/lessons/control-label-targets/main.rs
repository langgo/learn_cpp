fn main() {
    let mut kept = 0;
    'rows: for row in [1, 2] {
        for column in [1, 2] {
            if column == 1 { continue 'rows; }
            kept += row;
        }
    }
    let result = 'answer: { break 'answer 7; };
    println!("kept={kept} result={result}");
}
