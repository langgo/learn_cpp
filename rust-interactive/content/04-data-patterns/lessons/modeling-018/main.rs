enum Phase {
    Start,
    Stop,
}

fn describe(phase: Phase) {
    match phase {
        Phase::Start => println!("start"),
        Phase::Stop => println!("stop"),
    }
}

fn main() {
    describe(Phase::Start);
    describe(Phase::Stop);
}
