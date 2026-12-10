# Copyright 2012 Blamsoft, Inc.

use strict;
use warnings;
use File::Find;
use constant true => 1;
use constant false => 0;

my @files;
my %names;
my %gone = ();
my %saved = ();

my $again = true;
while ($again) {
	$again = false;

	@files = ();
	%names = ();
	%saved = ();

	print("Collecting...\n");
	find(\&collect, ".");

	print("Processing...\n");
	foreach (@files) {
		#print "File: $_\n";
		open (MYFILE, $_);
		while (<MYFILE>) {
	 		chomp;
			foreach my $name (keys %names) {
				if (/$name/) {
					$saved{$names{$name}} = true;
					delete($names{$name});
				}
			}
		}
		close MYFILE;
	}

	foreach (sort keys %names) {
		if ($saved{$names{$_}}) {
			next;
		} 
		if ($ARGV[0] and $ARGV[0] eq "-rm") {
			print "Deleting: $names{$_}\n";
			unlink($names{$_});
		}
		else {
			unless ($gone{$names{$_}}) { 
				print "Unused: $names{$_}\n";
				$gone{$names{$_}} = true;
			} 
		}
		$again = true;
	}
}
print "Done\n";

sub collect {
	if (-d or /\.lua/ or /\.pl/) {
		return;
	}
	my $file = $File::Find::name;
	if ($gone{$file} or $file =~ /\/Intermediate\// or $file =~ /\/Output\//) {
		return;
	}
	# Get names
	if (/(\w*\.dae)/ or /(\w*\.tga)/ or /(\w*\.png)/ or /(\w*\.sg)/) {
		$names{$1} = $file;
	}
	elsif (/materials_(\w*)\.library/) {
		my $namespace = "";
		open (MATERIAL, $_);
		my @lines = <MATERIAL>;
		close MATERIAL; 
		foreach my $line (@lines) {
			chomp($line);
			if ($line =~ /namespace\s*=\s*"(\w+)"/) {
				$namespace = $1;
			}
			if ($line =~ /id\s*=\s*"(\w+)"/) {
				$names{"$namespace.$1"} = $file; 	
			}
		}
	}
	elsif (/(\w*\.device)/) {
	}
	else {
		print "Error! $file\n";
	}
	# Get files
	if (/\.dae/ or /\.tga/ or /\.png/ or /\.lua/) {
		return;
	}
    push @files, $file;
}