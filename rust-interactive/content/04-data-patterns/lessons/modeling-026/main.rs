enum Input {
    Left(i32),
    Right(i32),
}

fn show(input: Input) {
    match input {
        Input::Left(value) | Input::Right(value) => println!("{}", value),
    }
}

fn main() {
    show(Input::Left(6));
    show(Input::Right(9));
}
