fn main() {
    let lines = ["", "", "title", "", "body", ""];
    let kept: Vec<&str> = lines
        .iter()
        .copied()
        .skip_while(|line| line.is_empty())
        .collect();
    println!("kept={kept:?}");
}
