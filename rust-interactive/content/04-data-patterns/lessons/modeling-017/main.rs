enum Command {
    Move { row: i32, column: i32 },
    Stop,
}

fn main() {
    let command = Command::Move { column: 5, row: 3 };
    match command {
        Command::Move { row: 3, column: 5 } => println!("position"),
        _ => println!("other"),
    }

    let stop = Command::Stop;
    match stop {
        Command::Stop => println!("stop"),
        _ => println!("other"),
    }
}
