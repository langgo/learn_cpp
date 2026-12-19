use non_exhaustive_example::Mode;

fn label(mode: &Mode) -> &'static str {
    match mode {
        Mode::Fast => "fast",
        Mode::Sized { .. } => "sized",
        _ => "future",
    }
}

fn main() {
    for mode in [Mode::Fast, Mode::Sized { width: 8 }] {
        println!("{} {}", label(&mode), mode.width());
    }
}
