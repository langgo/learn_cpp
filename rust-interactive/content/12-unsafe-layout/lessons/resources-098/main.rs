struct Draft {
    title: String,
    rev: u32,
}

fn main() {
    let draft = Draft { title: String::from("t"), rev: 1 };
    println!(
        "int={} string={} draft={} opt_string={} kept={}:{}",
        std::mem::needs_drop::<u32>(),
        std::mem::needs_drop::<String>(),
        std::mem::needs_drop::<Draft>(),
        std::mem::needs_drop::<Option<String>>(),
        draft.title,
        draft.rev
    );
    println!(
        "pair={} tuple={} manual={} phantom={}",
        std::mem::needs_drop::<(u32, u32)>(),
        std::mem::needs_drop::<(u32, String)>(),
        std::mem::needs_drop::<std::mem::ManuallyDrop<String>>(),
        std::mem::needs_drop::<std::marker::PhantomData<String>>()
    );
}
