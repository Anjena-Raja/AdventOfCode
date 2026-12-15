use std::env;
use std::fs;

fn main()
{
	let args: Vec<String> = env::args().collect();

	if args.len() != 2
	{
		panic!("Must supply one argument of input file.");
	}

	let file_path = &args[1];
	let contents = fs::read_to_string(file_path)
		.expect("Unable to read file.");

	for ch in contents.chars()
	{
		println!("{ch}: {}", char_instr_to_int(ch));
	}

}

fn char_instr_to_int(instruction: char) -> i8
{
	match instruction
	{
		'r' => 0,
		'o' => 1,
		'y' => 2,
		'g' => 3,
		'b' => 4,
		'v' => 5,
		_ => -1
	}
}
