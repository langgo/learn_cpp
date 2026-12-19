fn fallback() -> i32 {
    println!("build default");
    99
}

fn fallback_option() -> Option<i32> {
    Some(fallback())
}

fn main() {
    let value = Some(7);
    let chosen = value.unwrap_or(fallback());
    println!("{}", chosen);

    let configured = Some(0);
    println!("lazy={}", configured.unwrap_or_else(fallback));
    let eager = configured.or(Some(fallback()));
    let lazy = configured.or_else(fallback_option);
    println!("eager={eager:?}; lazy={lazy:?}");
}
