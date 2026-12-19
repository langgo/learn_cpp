enum Switch {
    On,
    Off,
}

fn report(state: Switch) {
    match state {
        Switch::On => println!("on"),
        Switch::Off => println!("off"),
    }
}

fn main() {
    report(Switch::On);
    report(Switch::Off);
}
