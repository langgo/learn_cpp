fn main() {
    let user = lesson::User::new("Ada");
    println!("{}", user.name());
    let _state = lesson::State::Ready;
}
