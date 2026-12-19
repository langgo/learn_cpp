use std::ffi::OsString;
use std::io::{self, Read, Write};
use std::process::{Command, Output, Stdio};

fn invoke(args: &[&str], input: &[u8]) -> Output {
    let mut child = Command::new(env!("CARGO_BIN_EXE_wordfreq"))
        .args(args).stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::piped())
        .spawn().unwrap();
    // 所有输入和输出均为本测试固定的小样本，不用于任意大输出程序。
    let written = child.stdin.take().unwrap().write_all(input);
    if let Err(error) = written {
        // 文件输入可先结束并关闭 stdin；由退出状态和完整输出判定契约。
        if error.kind() != io::ErrorKind::BrokenPipe {
        let killed = child.kill();let waited = child.wait();
        if let Err(e) = killed { eprintln!("cleanup kill: {e}"); }
        if let Err(e) = waited { eprintln!("cleanup wait: {e}"); }
        panic!("write child input: {error}");
        }
    }
    let start = std::time::Instant::now();
    loop {
        match child.try_wait() {
            Ok(Some(_)) => return child.wait_with_output().unwrap(),
            Ok(None) if start.elapsed() < std::time::Duration::from_millis(750) => std::thread::sleep(std::time::Duration::from_millis(1)),
            state => {
                let killed=child.kill();let waited=child.wait();
                if let Err(e)=killed { eprintln!("cleanup kill: {e}"); }
                if let Err(e)=waited { eprintln!("cleanup wait: {e}"); }
                panic!("controlled child failed to finish: {state:?}");
            }
        }
    }
}
// 每个测试独占一个目录；断言展开时也尝试清理，正常路径显式检查清理结果。
struct Fixture(std::path::PathBuf);
impl Fixture {
    fn new() -> Self {
        for index in 0..32 {
            let path=std::path::PathBuf::from(format!("wordfreq-test-{}-{index}",std::process::id()));
            match std::fs::create_dir(&path) {
                Ok(())=>return Self(path),
                Err(e) if e.kind()==io::ErrorKind::AlreadyExists=>continue,
                Err(e)=>panic!("fixture: {e}"),
            }
        }
        panic!("fixture candidates occupied");
    }
    fn close(self) { std::fs::remove_dir_all(&self.0).unwrap(); }
}
impl Drop for Fixture {
    fn drop(&mut self) {
        if let Err(e)=std::fs::remove_dir_all(&self.0) {
            if e.kind()!=io::ErrorKind::NotFound { eprintln!("fixture cleanup: {e}"); }
        }
    }
}
fn good(args: &[&str], input: &[u8], expected: &[u8]) {
    let output = invoke(args, input);
    assert!(output.status.success(), "{}", String::from_utf8_lossy(&output.stderr));
    assert_eq!(output.stdout, expected);
    assert!(output.stderr.is_empty());
}
fn bad(args: &[&str], input: &[u8]) {
    let output = invoke(args, input);
    assert!(!output.status.success(), "bad input reported success");
    assert!(output.stdout.is_empty(), "errors polluted word rows");
    assert!(!output.stderr.is_empty(), "missing error context");
}

#[test]
fn normal_text_and_repeated_lines() {
    good(&[], b"Rust rust\nGo", b"rust 2\ngo 1\n");
    good(&[], b"a\na\na", b"a 3\n");
}
#[test]
fn empty_input_has_no_rows() { good(&[], b"", b""); }
#[test]
fn top_is_applied_after_sorting() {
    good(&["--top", "1"], b"z a a", b"a 2\n");
    good(&["--top", "99"], b"a", b"a 1\n");
}
#[test]
fn equal_counts_use_ascending_word_order() { good(&[], b"z b a", b"a 1\nb 1\nz 1\n"); }
#[test]
fn file_input_uses_the_same_contract() {
    let fixture=Fixture::new();let path=fixture.0.join("normal.txt");
    std::fs::write(&path, "Rust rust\nGo").unwrap();
    good(&[path.to_str().unwrap()], b"ignored", b"rust 2\ngo 1\n");
    fixture.close();
}
#[test]
fn invalid_arguments_are_failures() {
    for args in [vec!["--top"], vec!["--top", "0"], vec!["--top", "-1"],
        vec!["--top", "x"], vec!["--unknown"], vec!["a", "b"],
        vec!["--top", "1", "--top", "2"], vec!["--top", "999999999999999999999999999999999999999"]] {
        bad(&args, b"");
    }
}
#[test]
fn invalid_utf8_is_rejected_on_both_sources() {
    bad(&[], &[0xff]);
    let fixture=Fixture::new();let path=fixture.0.join("invalid.txt");
    std::fs::write(&path, [0xff]).unwrap();
    bad(&[path.to_str().unwrap()], b"");
    fixture.close();
}
#[test]
fn missing_file_is_failure() { let fixture=Fixture::new();bad(&[fixture.0.join("missing.txt").to_str().unwrap()], b"");fixture.close(); }
#[test]
fn parser_preserves_paths_and_reports_structure() {
    assert_eq!(lesson::parse_args([OsString::from("--top"), OsString::from("0")]), Err(lesson::ArgsError::InvalidTop));
    assert_eq!(lesson::parse_args([OsString::from("--top")]), Err(lesson::ArgsError::MissingTop));
    #[cfg(unix)] {
        use std::os::unix::ffi::OsStringExt;
        let raw = OsString::from_vec(vec![0xff]);
        let config = lesson::parse_args([raw.clone()]).unwrap();
        assert_eq!(config.file.unwrap().into_os_string(), raw);
    }
}
#[test]
fn whitespace_lowercase_and_punctuation_contract() {
    assert_eq!(lesson::words("Rust\tRUST\nGo!"), vec!["rust", "rust", "go!"]);
    assert_eq!(lesson::words("İ"), vec!["i\u{307}"]);
    // Unicode lowercase 与完整 case folding 不相同：ß 不会变为 ss。
    assert_eq!(lesson::words("ß SS"), vec!["ß", "ss"]);
}
struct BrokenReader;
impl Read for BrokenReader {
    fn read(&mut self, _: &mut [u8]) -> io::Result<usize> { Err(io::Error::other("reader failed")) }
}
#[test]
fn read_error_is_not_swallowed() { assert!(lesson::read_input(None, BrokenReader).is_err()); }
struct BrokenWriter;
impl Write for BrokenWriter {
    fn write(&mut self, _: &[u8]) -> io::Result<usize> { Err(io::Error::other("writer failed")) }
    fn flush(&mut self) -> io::Result<()> { Ok(()) }
}
#[test]
fn write_error_is_propagated() {
    assert!(lesson::write_rows(vec![("rust".to_owned(), 2)], None, BrokenWriter).is_err());
}

struct ForbiddenReader;
impl Read for ForbiddenReader { fn read(&mut self,_:&mut [u8])->io::Result<usize>{panic!("input must not be read for invalid args");} }
#[test]
fn invalid_args_are_rejected_before_reading(){
    let mut output=Vec::new();
    assert!(lesson::execute([OsString::from("--top"),OsString::from("0")],ForbiddenReader,&mut output).is_err());
    assert!(output.is_empty());
}
struct PrefixThenError { bytes:Vec<u8>, remaining:usize }
impl Write for PrefixThenError {
    fn write(&mut self,bytes:&[u8])->io::Result<usize>{
        if self.remaining==0{return Err(io::Error::other("controlled output failed"));}
        let count=bytes.len().min(self.remaining);self.bytes.extend_from_slice(&bytes[..count]);self.remaining-=count;Ok(count)
    }
    fn flush(&mut self)->io::Result<()>{Ok(())}
}
#[test]
fn output_error_may_leave_an_already_written_prefix(){
    let mut output=PrefixThenError{bytes:Vec::new(),remaining:2};
    assert!(lesson::execute(Vec::<OsString>::new(),&b"rust"[..],&mut output).is_err());
    assert_eq!(output.bytes,b"ru");
}

#[test]
fn comparator_uses_the_word_when_counts_are_equal(){assert_eq!(lesson::compare_counts(&("z".to_owned(),1), &("a".to_owned(),1)),std::cmp::Ordering::Greater);}
