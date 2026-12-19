struct Score {
    value: i32,
}

fn main() {
    let mut score = Score { value: 4 };
    score.value = 9;
    println!("{}", score.value);
}
